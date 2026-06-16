
#include "hardware/JY61P/jy61p.h"
#include "stdio.h"
#include "string.h"
#include "communicate/iic.h"


static Gyro_Struct Gyro_Structure;

float initAngle;

void jy61p_Init(void)
{

	/*================Z轴归零==================*/

	// 寄存器解锁
	uint8_t unlock_reg1[2] = {0x88,0xB5};
	I2C_HW_sendArray(IIC_ADDR,UN_REG,unlock_reg1,2);
	delay_ms(200);
	// Z轴归零
	uint8_t z_axis_reg[2] = {0x04,0x00};
	I2C_HW_sendArray(IIC_ADDR,ANGLE_REFER_REG,z_axis_reg,2);
	delay_ms(200);
	// 保存
	uint8_t save_reg1[2] = {0x00,0x00};
	I2C_HW_sendArray(IIC_ADDR,SAVE_REG,save_reg1,2);
	delay_ms(200);

	/*================角度归零==================*/

	// 寄存器解锁
	uint8_t unlock_reg[2] = {0x88,0xB5};
	I2C_HW_sendArray(IIC_ADDR,UN_REG,unlock_reg,2);
	delay_ms(200);
	// 角度归零
	uint8_t angle_reg[2] = {0x08,0x00};
	I2C_HW_sendArray(IIC_ADDR,ANGLE_REFER_REG,angle_reg,2);
	delay_ms(200);
	// 保存
	uint8_t save_reg[2] = {0x00,0x00};
	I2C_HW_sendArray(IIC_ADDR,SAVE_REG,save_reg,2);
	delay_ms(200);

	// 清空结构体
	memset((void *)&Gyro_Structure,0,sizeof(Gyro_Structure));
}




/******************************************************************
 * 函 数 名 称：get_angle
 * 函 数 说 明：读角度数据
 * 函 数 形 参：无
 * 函 数 返 回：返回结构体
 * 作       者：LCKFB
 * 备       注：无
******************************************************************/

uint8_t sda_angle[6] = {0};

Gyro_Struct *get_angle(void)
{
	// 数据缓存
	//uint8_t sda_angle[6] = {0};

	int ret = 0;

	// 清空数据缓存
	memset((void *)sda_angle,0,sizeof(sda_angle));

	// 读取寄存器数据
	ret	= I2C_HW_applyArray(IIC_ADDR,0x3D,sda_angle,6);

	if(ret == 0)
	{
		// 读取失败
		lc_printf("\nRead Error\r\n");
	}

	#if GYRO_DEBUG

	lc_printf("RollL = %x\r\n",sda_angle[0]);
	lc_printf("RollH = %x\r\n",sda_angle[1]);
	lc_printf("PitchL = %x\r\n",sda_angle[2]);
	lc_printf("PitchH = %x\r\n",sda_angle[3]);
	lc_printf("YawL = %x\r\n",sda_angle[4]);
	lc_printf("YawH = %x\r\n",sda_angle[5]);

	#endif

    // 计算 RollX, PitchY 和 YawZ 并确保它们在 -180 到 180 的范围内
    float RollX = (float)(((sda_angle[1] << 8) | sda_angle[0]) / 32768.0 * 180.0);
    if (RollX > 180.0)
    {
        RollX -= 360.0;
    }
    else if (RollX < -180.0)
    {
        RollX += 360.0;
    }

    float PitchY = (float)(((sda_angle[3] << 8) | sda_angle[2]) / 32768.0 * 180.0);
    if (PitchY > 180.0)
    {
        PitchY -= 360.0;
    }
    else if (PitchY < -180.0)
    {
        PitchY += 360.0;
    }

    float YawZ = (float)(((sda_angle[5] << 8) | sda_angle[4]) / 32768.0 * 180.0);
    if (YawZ > 180.0)
    {
        YawZ -= 360.0;
    }
    else if (YawZ < -180.0)
    {
        YawZ += 360.0;
    }

    // 将计算结果保存到结构体中
    Gyro_Structure.x = RollX;
    Gyro_Structure.y = PitchY;
    Gyro_Structure.z = YawZ;

	// 返回角度数据
	return &Gyro_Structure;
}




uint8_t get_angle_Z(float* z){
	// 数据缓存
	//uint8_t sda_angle[6] = {0};

	int ret = 0;

	// 清空数据缓存
	memset((void *)sda_angle,0,sizeof(sda_angle));

	// 读取寄存器数据
	ret	= I2C_HW_applyArray(IIC_ADDR,0x3D,sda_angle,6);

	if(ret){
		lc_printf("\nRead Error\r\n");
		return 1;
	}
	float YawZ = (float)(((sda_angle[5] << 8) | sda_angle[4]) / 32768.0 * 180.0);
    if (YawZ > 180.0)
    {
        YawZ -= 360.0;
    }
    else if (YawZ < -180.0)
    {
        YawZ += 360.0;
    }
	*z=YawZ;
	return 0;
}





uint8_t get_angle_X(float* x){
	// 数据缓存
	//uint8_t sda_angle[6] = {0};

	int ret = 0;

	// 清空数据缓存
	memset((void *)sda_angle,0,sizeof(sda_angle));

	// 读取寄存器数据
	ret	= I2C_HW_applyArray(IIC_ADDR,0x3D,sda_angle,6);

	if(ret){
		lc_printf("\nRead Error\r\n");
		return 1;
	}

    // 计算 RollX, PitchY 和 YawZ 并确保它们在 -180 到 180 的范围内
    float RollX = (float)(((sda_angle[1] << 8) | sda_angle[0]) / 32768.0 * 180.0);
    if (RollX > 180.0)
    {
        RollX -= 360.0;
    }
    else if (RollX < -180.0)
    {
        RollX += 360.0;
    }
	*x=RollX;
	return 0;


/*
    float PitchY = (float)(((sda_angle[3] << 8) | sda_angle[2]) / 32768.0 * 180.0);
    if (PitchY > 180.0)
    {
        PitchY -= 360.0;
    }
    else if (PitchY < -180.0)
    {
        PitchY += 360.0;
    }

    float YawZ = (float)(((sda_angle[5] << 8) | sda_angle[4]) / 32768.0 * 180.0);
    if (YawZ > 180.0)
    {
        YawZ -= 360.0;
    }
    else if (YawZ < -180.0)
    {
        YawZ += 360.0;
    }

    // 将计算结果保存到结构体中
    Gyro_Structure.x = RollX;
    Gyro_Structure.y = PitchY;
    Gyro_Structure.z = YawZ;

	// 返回角度数据
	return &Gyro_Structure;
	}
	*/

}
