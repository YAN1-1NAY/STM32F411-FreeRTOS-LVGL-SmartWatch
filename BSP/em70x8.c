#include "em70x8.h"

#define CLK_ENABLE __HAL_RCC_GPIOB_CLK_ENABLE();
iic_bus_t EM7028_bus = 
{
	.IIC_SDA_PORT = GPIOB,
	.IIC_SCL_PORT = GPIOB,
	.IIC_SDA_PIN  = GPIO_PIN_13,
	.IIC_SCL_PIN  = GPIO_PIN_14,
};

uint8_t  EM7028_ReadOneReg(unsigned char RegAddr)
{
	unsigned char dat;
	dat = IIC_Read_One_Byte(&EM7028_bus, EM7028_ADDR, RegAddr);
	return dat;
}

void  EM7028_WriteOneReg(unsigned char RegAddr, unsigned char dat)
{
	IIC_Write_One_Byte(&EM7028_bus, EM7028_ADDR, RegAddr, dat);
}

uint8_t EM7028_Get_ID()
{
	return EM7028_ReadOneReg(ID_REG);
}

uint8_t EM7028_hrs_init()
{
	uint8_t i = 5;
	
	CLK_ENABLE;
	IICInit(&EM7028_bus);
	
	while(EM7028_Get_ID() != 0x36 && i)
	{
		HAL_Delay(100);
		i--;
	}
	if(!i)
	{return 1;}
	EM7028_WriteOneReg(HRS_CFG,0x00);				
	// 启用 HRS1，禁用 HRS2
	// 启用心率测量，点亮 LED1，仅启用红光和红外传感器。
	// LED1 点亮时，测量结果存入 HRS_DATA0。
	EM7028_WriteOneReg(HRS2_DATA_OFFSET, 0x00);
	// 偏移量为 0
	EM7028_WriteOneReg(HRS2_GAIN_CTRL, 0x7f);		
	// HRS2 增益为 1
	EM7028_WriteOneReg(HRS1_CTRL, 0x47);
	// HRS1 增益为 1，量程为 8，频率为 2.62144 MHz（1.5625 ms），分辨率为 16 位，HRS1 模式
	EM7028_WriteOneReg(INT_CTRL, 0x00);
	// LED 设定电流为 2.5 mA
	return 0;
}

uint8_t EM7028_hrs_Enable()
{
	uint8_t i = 5;
	while(EM7028_Get_ID() != 0x36 && i)
	{
		HAL_Delay(100);
		i--;
	}
	if(!i)
	{return 1;}
	EM7028_WriteOneReg(HRS_CFG,0x08);
	return 0;
}

uint8_t EM7028_hrs_DisEnable()
{
	uint8_t i = 5;
	while(EM7028_Get_ID() != 0x36 && i)
	{
		HAL_Delay(100);
		i--;
	}
	if(!i)
	{return 1;}
	EM7028_WriteOneReg(HRS_CFG,0x00);
	return 0;
}

uint16_t EM7028_Get_HRS1(void)
{
	uint16_t dat;
	dat = EM7028_ReadOneReg(HRS1_DATA0_H);
	dat <<= 8;
	dat |= EM7028_ReadOneReg(HRS1_DATA0_L);
	return dat;
}

