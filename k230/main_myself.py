import time, os, gc
import image
from media.sensor import Sensor, CAM_CHN_ID_0
from media.display import *
from media.media import MediaManager
from machine import TOUCH
from ybUtils.YbKey import YbKey
from ybUtils.YbUart import YbUart

#加入自己写的函数
from grey_threshold import run_threshold_ui
from change_2_correct import detect
#分辨率
WIDTH, HEIGHT = 320,240
DISP_W = 640  # 或 800
DISP_H = 480  # 或 480
#按键
key = YbKey()

#串口
uart = YbUart()
#初始化
sensor = Sensor(fps=30)
sensor.reset()
sensor.set_framesize(chn=CAM_CHN_ID_0, width=WIDTH, height=HEIGHT)
sensor.set_pixformat(Sensor.RGB565, chn=CAM_CHN_ID_0)
Display.init(Display.ST7701, to_ide=True)
MediaManager.init()
sensor.run()
#触屏初始化
tp  = TOUCH(0)
#自定义阈值
MY_THRESHOLDS = [
    [108,4],
    [3,58]
]

def draw_touch_btn(img, tp,
                   x, y, w, h,
                   text, text_color=(0, 0, 0),
                   bg_color=(0, 255, 255), thickness=5,
                   font_size=25,
                   text_dx=0, text_dy=0):

    img.draw_rectangle(int(x), int(y), int(w), int(h),
                       color=bg_color, thickness=int(thickness))
    img.draw_string_advanced(
        int(x + (w - len(text) * font_size * 0.6) // 2 + text_dx),
        int(y + (h - font_size) // 2 + text_dy),
        int(font_size),
        text,
        color=text_color
    )

    points = tp.read(1)
    touch = points[0] if points else None
    if touch:
        tx = touch.x - x_offset
        ty = touch.y - y_offset
        if x <= tx <= x + w and y <= ty <= y + h:
            return True
        #返回 True 表示按钮被按下
    return False

#主界面
while True:
    x_offset = (DISP_W - WIDTH) // 2
    y_offset = (DISP_H - HEIGHT) // 2
    os.exitpoint()
    img = sensor.snapshot(chn=CAM_CHN_ID_0)
    img.clear()
    img.draw_rectangle(0, 0, WIDTH, HEIGHT, color=(255,255,255), fill=True)

    #自定义触屏按键，自己加
    if draw_touch_btn(img, tp,
                      10, y=10,
                      w=100, h=100,
                      text="LAB设置",
                      font_size=25):
        print("进入阈值调节")
        MY_THRESHOLDS=run_threshold_ui(sensor, tp, key, MY_THRESHOLDS, WIDTH, HEIGHT)
    if draw_touch_btn(img, tp,
                      115, y=10,
                      w=100, h=100,
                      text="模式1",
                      font_size=25):
        print("进入模式1")
        detect(sensor,  uart,MY_THRESHOLDS)
    Display.show_image(img, x_offset, y_offset)
    gc.collect()
    time.sleep_ms(50)
