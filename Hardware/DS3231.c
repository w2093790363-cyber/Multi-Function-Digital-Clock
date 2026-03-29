#include "stm32f10x.h"                  // Device header
#include "DS3231.h"

#define DS3231_ADDRESS 0x68

void DS3231_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	I2C_InitTypeDef I2C_InitStructure;
	I2C_InitStructure.I2C_Ack = ENABLE;
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
	I2C_InitStructure.I2C_ClockSpeed = 100000;
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1 = 0x00;
	I2C_Init(I2C2,&I2C_InitStructure);
	
	I2C_Cmd(I2C2,ENABLE);
}

//向DS3231指定寄存器写一个字节
void DS3231_WriteByte(uint8_t reg,uint8_t data)
{
	I2C_GenerateSTART(I2C2,ENABLE);//发送起始信号
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT));//检测EV5
	
	I2C_Send7bitAddress(I2C2,DS3231_ADDRESS << 1,I2C_Direction_Transmitter);//发送从机地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
	
	I2C_SendData(I2C2,reg);//发送寄存器地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTING));
	
	I2C_SendData(I2C2,data);//发送数据
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTED));
	
	I2C_GenerateSTOP(I2C2,ENABLE);	
}

//向DS3231指定寄存器读一个字节
uint8_t DS3231_ReadByte(uint8_t reg)
{
	uint8_t Data;
	
	I2C_GenerateSTART(I2C2,ENABLE);//发送起始信号
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT));//检测EV5
	
	I2C_Send7bitAddress(I2C2,DS3231_ADDRESS << 1,I2C_Direction_Transmitter);//发送从机地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
	
	I2C_SendData(I2C2,reg);//发送寄存器地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTING));
	
	//
	I2C_GenerateSTART(I2C2,ENABLE);//发送起始信号
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT));//检测
	
	I2C_Send7bitAddress(I2C2,DS3231_ADDRESS << 1,I2C_Direction_Receiver);//发送从机地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
	
	I2C_AcknowledgeConfig(I2C2,DISABLE);
	I2C_GenerateSTOP(I2C2,ENABLE);
	while(!I2C_CheckEvent(I2C2, I2C_EVENT_MASTER_BYTE_RECEIVED));
	
	Data = I2C_ReceiveData(I2C2);
	
	I2C_AcknowledgeConfig(I2C2,ENABLE);
	
	return Data;
}

//向DS3231指定寄存器连续读个字节
void DS3231_ReadBytes(uint8_t reg,uint8_t *buf,uint8_t len)
{
	I2C_GenerateSTART(I2C2,ENABLE);//发送起始信号
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT));//检测EV5
	
	I2C_Send7bitAddress(I2C2,DS3231_ADDRESS << 1,I2C_Direction_Transmitter);//发送从机地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
	
	I2C_SendData(I2C2,reg);//发送寄存器地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_BYTE_TRANSMITTING));
	
	//
	I2C_GenerateSTART(I2C2,ENABLE);//发送起始信号
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_MODE_SELECT));//检测
	
	I2C_Send7bitAddress(I2C2,DS3231_ADDRESS << 1,I2C_Direction_Receiver);//发送从机地址
	while(!I2C_CheckEvent(I2C2,I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));
	
	for(uint8_t i = 0;i < len;i ++)
	{
		if(i == len - 1)
		{
			I2C_AcknowledgeConfig(I2C2, DISABLE);  // 最后一字节不ACK
            I2C_GenerateSTOP(I2C2, ENABLE);
		}
		while(!I2C_CheckEvent(I2C2, I2C_EVENT_MASTER_BYTE_RECEIVED));
		buf[i] = I2C_ReceiveData(I2C2);
	}
	
	I2C_AcknowledgeConfig(I2C2, ENABLE);
}

uint8_t BCD_To_Dec(uint8_t bcd)
{
	return (bcd >> 4) * 10 +(bcd & 0x0F);	
}

uint8_t Dec_To_BCD(uint8_t dec)
{
	return ((dec / 10) << 4) | (dec % 10);
}

// 设置时间
void DS3231_SetTime(DS3231_Time *t)
{
    DS3231_WriteByte(0x00, Dec_To_BCD(t->sec));
    DS3231_WriteByte(0x01, Dec_To_BCD(t->min));
    DS3231_WriteByte(0x02, Dec_To_BCD(t->hour));
    DS3231_WriteByte(0x03, Dec_To_BCD(t->week));
    DS3231_WriteByte(0x04, Dec_To_BCD(t->day));
    DS3231_WriteByte(0x05, Dec_To_BCD(t->month));
    DS3231_WriteByte(0x06, Dec_To_BCD(t->year));
}

void DS3231_GetTime(DS3231_Time *t)
{
	uint8_t buf[7];
	DS3231_ReadBytes(0x00,buf,7);
	
	t -> sec = BCD_To_Dec(buf[0] & 0x7F);//屏蔽最高位
	t -> min = BCD_To_Dec(buf[1] & 0x7F);
	t -> hour = BCD_To_Dec(buf[2] & 0x3F);
	t -> week = BCD_To_Dec(buf[3] & 0x07);
	t -> day = BCD_To_Dec(buf[4] & 0x3F);
	t -> month = BCD_To_Dec(buf[5] & 0x1F);
	t -> year = BCD_To_Dec(buf[6]);
}

float DS3231_GetTemp(void)
{
	uint8_t buf[2];
	DS3231_ReadBytes(0x11,buf,2);
	return (float)(int8_t)buf[0] + (buf[1] >> 6) * 0.25f;
}

void DS3231_SetAlarmTime(DS3231_Time *alm)
{
	DS3231_WriteByte(0x07, 0x80);                    // 秒：bit7=1表示忽略秒匹配
    DS3231_WriteByte(0x08, Dec_To_BCD(alm->min));
    DS3231_WriteByte(0x09, Dec_To_BCD(alm->hour));
    DS3231_WriteByte(0x0A, 0x80);                    // 日：bit7=1表示忽略日匹配
}

void DS3231_GetAlarmTime(DS3231_Time *alm)
{
	uint8_t buf[4];
    DS3231_ReadBytes(0x07, buf, 4);
    alm->min  = BCD_To_Dec(buf[1] & 0x7F);  // 屏蔽bit7
    alm->hour = BCD_To_Dec(buf[2] & 0x3F);  // 屏蔽高两位
}


