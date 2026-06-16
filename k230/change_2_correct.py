import time
import os
import sys
import math

from media.sensor import *
from media.display import *
from media.media import *
from time import ticks_ms
from ybUtils.YbUart import YbUart
from machine import UART
from ybUtils.YbKey import YbKey

key = YbKey()

WIDTH = 320
HEIGHT = 240

DISP_W = 640  # 或 800
DISP_H = 480  # 或 480

X_current=175
Y_current=128
count=0



#————————————————————————————色块识别函数——————————————————————————
def find_white_blob_in_rect(img, roi):
    # roi: (x, y, w, h)
    # 这里假设白色阈值为 (220, 255, 0, 30, 0, 30)，可根据实际调整
    white_threshold = (44, 90, -13, 98, -26, 37)
    blobs = img.find_blobs([white_threshold], roi=roi, x_stride=5, y_stride=5,
                           area_threshold=200,pixels_threshold=1000,  merge=True)
    return blobs

#————————————————————————————————————————————————————————————————


# 角点排序与对角线校正
def sort_corners_clockwise(corners):
    corners = sorted(corners, key=lambda p: (p[1], p[0]))
    top2 = sorted(corners[:2], key=lambda p: p[0])
    bottom2 = sorted(corners[2:], key=lambda p: p[0])
    return [top2[0], top2[1], bottom2[1], bottom2[0]]

def get_intersection(p1, p2, p3, p4):
    def line(p1, p2):
        A = p1[1] - p2[1]
        B = p2[0] - p1[0]
        C = p1[0]*p2[1] - p2[0]*p1[1]
        return A, B, -C
    L1 = line(p1, p2)
    L2 = line(p3, p4)
    D = L1[0]*L2[1] - L1[1]*L2[0]
    if D == 0:
        return None
    x = (L1[1]*L2[2] - L1[2]*L2[1]) / D
    y = (L1[2]*L2[0] - L1[0]*L2[2]) / D
    return int(x), int(y)


#————————————————————————————矩形识别函数—————————————————————————


def are_rects_similar(c1, c2,  center_tol=30):

    cx1 = sum([p[0] for p in c1]) / 4
    cy1 = sum([p[1] for p in c1]) / 4
    cx2 = sum([p[0] for p in c2]) / 4
    cy2 = sum([p[1] for p in c2]) / 4
    if abs(cx1 - cx2) > center_tol or abs(cy1 - cy2) > center_tol:
        return False
    return True

def angle_cos(p0, p1, p2):
    # 计算p0p1与p1p2的夹角余弦
    dx1, dy1 = p0[0]-p1[0], p0[1]-p1[1]
    dx2, dy2 = p2[0]-p1[0], p2[1]-p1[1]
    dot = dx1*dx2 + dy1*dy2
    norm1 = math.sqrt(dx1*dx1 + dy1*dy1)
    norm2 = math.sqrt(dx2*dx2 + dy2*dy2)
    if norm1 == 0 or norm2 == 0:
        return 1
    return dot / (norm1 * norm2)

def is_valid_rectangle(corners, min_area=200, angle_tol=0.3,max_area=12000):    #原值10000
    # 面积筛选
    def dist(p1, p2):
        return ((p1[0]-p2[0])**2 + (p1[1]-p2[1])**2) ** 0.5
    if len(corners) != 4:
        return False
    w = dist(corners[0], corners[1])
    h = dist(corners[1], corners[2])
    area = w * h
    if area < min_area:
        return False
    if area > max_area:
        return False
    # 四角接近90度
    for i in range(4):
        cos_angle = angle_cos(corners[i-1], corners[i], corners[(i+1)%4])
        if abs(cos_angle) > angle_tol:  # 余弦接近0才是直角
            return False
    return True
#————————————————————————————————————————————————————————————————

#—————————————————————————————数据包构建函数———————————————————————————
'''
@brief:     构建目标点数据包
@param:     X_current: 当前点的X坐标
            Y_current: 当前点的Y坐标
@return:    bytes数据包
'''
def build_packet_points(X_current, Y_current,X_target, Y_target):
    header_byte = b'\xFF'
    footer = b'\xFE'
    packet = bytearray()
    packet.append(header_byte[0])
    def safe_byte(val):
        return 0xFD if val in (0xFE, 0xFF) else val

    X_current_high_byte = safe_byte((X_current >> 8) & 0xFF)
    X_current_low_byte  = safe_byte(X_current & 0xFF)
    Y_current_high_byte = safe_byte((Y_current >> 8) & 0xFF)
    Y_current_low_byte  = safe_byte(Y_current & 0xFF)
    X_target_high_byte  = safe_byte((X_target >> 8) & 0xFF)
    X_target_low_byte   = safe_byte(X_target & 0xFF)
    Y_target_high_byte  = safe_byte((Y_target >> 8) & 0xFF)
    Y_target_low_byte   = safe_byte(Y_target & 0xFF)

    packet.append(X_current_high_byte)
    packet.append(X_current_low_byte)
    packet.append(Y_current_high_byte)
    packet.append(Y_current_low_byte)
    packet.append(X_target_high_byte)
    packet.append(X_target_low_byte)
    packet.append(Y_target_high_byte)
    packet.append(Y_target_low_byte)


    packet.append(footer[0])
    return bytes(packet)
"""
@brief:     发送数据包
@param:     packet: 要发送的数据包 (bytes)
@return:    实际发送的字节数
"""
def send_packet(packet):
    try:
        bytes_sent = uart.write(packet)
        #print(f"发送 {bytes_sent} 字节: {packet.hex(' ').upper()}")
        return bytes_sent
    except Exception as e:
        print(f"发送失败: {e}")
        return 0
#————————————————————————————————————————————————————————————————


def detect(sensor, uart, THRESHOLDS_input):
    global X_current, Y_current, count

    clock = time.clock()

    THRESHOLDS = THRESHOLDS_input
    min_val = THRESHOLDS[0][0]  # 第一组的最小值
    max_val = THRESHOLDS[0][1]  # 第一组的最大值

    x_offset = (DISP_W - WIDTH) // 2
    y_offset = (DISP_H - HEIGHT) // 2

    while True:
        if key.is_pressed():
            time.sleep(0.05)
            return
        clock.tick()
        os.exitpoint()
        img = sensor.snapshot(chn=CAM_CHN_ID_0)
        valid_rects = []

        # 矩形识别，可以用来找矩形的四个角的坐标
        img_rect = img.to_grayscale(copy=True)
        img_rect = img_rect.binary([(min_val, max_val)])
        rects = img_rect.find_rects(threshold=9000)

        if not rects == None:
            for rect in rects or []:
                corner = rect.corners()
                if is_valid_rectangle(corner, min_area=200, angle_tol=0.3, max_area=12000):
                    cx = int(sum([p[0] for p in corner]) / 4)
                    cy = int(sum([p[1] for p in corner]) / 4)
                    # 计算面积
                    def dist(p1, p2):
                        return ((p1[0]-p2[0])**2 + (p1[1]-p2[1])**2) ** 0.5
                    w = dist(corner[0], corner[1])
                    h = dist(corner[1], corner[2])
                    area = w * h
                    valid_rects.append((area, rect, corner, cx, cy))
        if valid_rects:
            # 选面积最大的那个
            area, rect, corner, cx, cy = max(valid_rects, key=lambda x: x[0])
            x_min = min([p[0] for p in corner])
            x_max = max([p[0] for p in corner])
            y_min = min([p[1] for p in corner])
            y_max = max([p[1] for p in corner])
            roi = (x_min, y_min, x_max - x_min, y_max - y_min)
            blobs = find_white_blob_in_rect(img, roi)
            flag = 0
            if blobs:
                flag = 1
            if flag == 1:
                # 对角线校正中心点
                corner_correct = sort_corners_clockwise(corner)
                result = get_intersection(corner_correct[0], corner_correct[2], corner_correct[1], corner_correct[3])
                if result is not None:
                    X_correct, Y_correct = result
                    X_correct = abs(X_correct)
                    Y_correct = abs(Y_correct)
                    print("矫正中心点: ({}, {})".format(X_correct, Y_correct))
                    img.draw_cross(X_correct, Y_correct, color=(255, 0, 0), size=5, thickness=3)
                    # 用矫正中心点作为发送坐标
                    cx_disp = X_correct + x_offset
                    cy_disp = Y_correct + y_offset
                else:
                    # 如果无法计算交点，仍用几何中心点
                    cx_disp = cx + x_offset
                    cy_disp = cy + y_offset

                # 画矩形
                img.draw_line(corner[0][0], corner[0][1], corner[1][0], corner[1][1], color=(0, 255, 0), thickness=2)
                img.draw_line(corner[2][0], corner[2][1], corner[1][0], corner[1][1], color=(0, 255, 0), thickness=2)
                img.draw_line(corner[2][0], corner[2][1], corner[3][0], corner[3][1], color=(0, 255, 0), thickness=2)
                img.draw_line(corner[0][0], corner[0][1], corner[3][0], corner[3][1], color=(0, 255, 0), thickness=2)
                print("当前帧最优矩形中心点: ({}, {})".format(cx, cy))
                img.draw_cross(cx, cy, color=(0, 255, 0), size=5, thickness=1)

                X_disp = X_current + x_offset
                Y_disp = Y_current + y_offset

                packet = build_packet_points(X_disp, Y_disp, cx_disp, cy_disp)
                send_packet(packet)
                count = count + 1
                img.draw_string_advanced(20, 20, 20, "count: {}".format(count), color=(255, 0, 0))
                print(count)

        img.draw_string_advanced(0, 0, 20, "fps: {}".format(clock.fps()), color=(255, 0, 0))
        # 当前点标记
        for i in range(X_current-3, X_current+3):
            for j in range(Y_current-3, Y_current+3):
                img.set_pixel(i, j, (255, 0, 0))

        Display.show_image(img, x_offset, y_offset)
        time.sleep_ms(1)
