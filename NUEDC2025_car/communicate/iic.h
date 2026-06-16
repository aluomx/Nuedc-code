#ifndef __USER_IIC_H_
#define __USER_IIC_H_

#include "stdint.h"

//重要提示：所有ADDR参数采用左对齐输入。
 
void I2C_HW_Init(void);
void I2C_HW_Start(void);
void I2C_HW_Stop(void);
void I2C_HW_SendByte(uint8_t Byte);
uint8_t I2C_HW_R_SDA(void);
uint8_t I2C_HW_ReceiveByte(void);
void I2C_HW_SendAck(uint8_t AckBit);
uint8_t I2C_HW_ReceiveAck(void);
void I2C_HW_W_SCL(uint8_t BitValue);
void I2C_HW_W_SDA(uint8_t BitValue);
void Delay_us(uint16_t us);

/**
 * @brief 向I2C设备发送一串命令字节
 *
 * @param addr   7位I2C地址（左对齐）
 * @param cmd    指向命令字节数组的指针
 * @param length 命令字节的数量
 * @return uint8_t
 *         0：发送成功
 *         1：发送设备地址时ACK失败
 *         2：发送命令字节时ACK失败
 */
uint8_t I2C_HW_sendCmd(uint8_t addr, uint8_t *cmd, uint8_t length);
uint8_t I2C_HW_sendArray(uint8_t addr, uint8_t reg, uint8_t* data, uint32_t length);
/**
 * @brief 从I2C设备接收一串数据字节
 *
 * @param addr   7位I2C地址（左对齐）
 * @param data   接收数据缓冲区指针
 * @param length 期望接收的字节数量
 * @return uint8_t
 *         0：接收成功
 *         1：发送读地址时ACK失败
 */
uint8_t I2C_HW_recvData(uint8_t addr, uint8_t *data, uint8_t length);
 

/**
 * @brief 向I2C设备发送命令并读取一个字节
 *
 * @param addr 7位I2C地址（左对齐）
 * @param cmd  要发送的命令字节
 * @return uint8_t
 *         接收到的单字节数据
 *
 * @note
 *         本函数没有进行错误处理，若通信失败，返回值可能无效。
 */
uint8_t I2C_HW_applyData(uint8_t addr,uint8_t cmd);


/**
 * @brief 从I2C设备指定寄存器读取多字节数据
 *
 * @param addr   7位I2C地址（左对齐）
 * @param reg    寄存器地址（命令字节）
 * @param data   用于接收数据的缓冲区
 * @param length 要读取的字节数量
 * @return uint8_t
 *         0：读取成功
 *         1：通信错误（如ACK失败）
 *
 * @note
 *         本函数先写寄存器地址，然后发出Repeated START，再读数据。
 */
uint8_t I2C_HW_applyArray(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t length);


#endif