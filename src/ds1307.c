#include "ds1307.h"

#define SLV_ADDR	0x68

static void Transfer(I2C_Handle *handle, uint8_t *data, uint32_t size);
static void Receive(I2C_Handle *handle, uint8_t reg, uint8_t *data, uint32_t size);
static uint8_t Bin_to_BCD(uint8_t val);
static uint8_t BCD_to_Bin(uint8_t val);

void DS1307_Init(I2C_Handle *handle)
{
	uint8_t data[] = {0x0, 0x0};
	Transfer(handle, data, sizeof(data));
}

void DS1307_DeInit(I2C_Handle *handle)
{
	uint8_t data[] = {0x0, 0x80};	
	Transfer(handle, data, sizeof(data));
}

void DS1307_GetTime(I2C_Handle *handle, DS1307_Time *time)
{
	uint8_t data[7];
	Receive(handle, 0x0, data, sizeof(data));

	time->seconds = BCD_to_Bin(data[0] & ~(0x1U << 7));
	time->minutes = BCD_to_Bin(data[1]);
	if(data[2] >> 6)
	{
		time->is_12hr = 1;
		time->is_PM = (data[2] >> 5) & 0x1U;
		time->hours = BCD_to_Bin((data[2] & 0x1F));
	}
	else
	{
		time->is_12hr = 0;
		time->hours = BCD_to_Bin(data[2] & 0x3F);
	}
	time->day = data[3];
	time->date = BCD_to_Bin(data[4]);
	time->month = BCD_to_Bin(data[5]);
	time->year = BCD_to_Bin(data[6]);
}

void DS1307_SetTime(I2C_Handle *handle, DS1307_Time *time)
{
	uint8_t data[8];
	data[0] = 0x0;
	data[1] = Bin_to_BCD(time->seconds);
	data[2] = Bin_to_BCD(time->minutes);
	if(time->is_12hr)
	{
		data[3] = Bin_to_BCD(time->hours) | (time->is_PM << 5) | (0x1U << 6);
	}
	else
	{
		data[3] = Bin_to_BCD(time->hours);
	}
	data[4] = time->day;
	data[5] = Bin_to_BCD(time->date);
	data[6] = Bin_to_BCD(time->month);
	data[7] = Bin_to_BCD(time->year);

	Transfer(handle, data, sizeof(data));
}

static void Transfer(I2C_Handle *handle, uint8_t *data, uint32_t size)
{
	I2C_Transfer_Pol(handle, data, size, SLV_ADDR);
}
static void Receive(I2C_Handle *handle, uint8_t reg, uint8_t *data, uint32_t size)
{
	I2C_Transfer_Pol(handle, &reg, 1, SLV_ADDR);
	I2C_Receive_Pol(handle ,data, size, SLV_ADDR);
}

static uint8_t BCD_to_Bin(uint8_t val)
{
	uint8_t a, b;

	a = (val >> 4) * 10;
	b = val & 0x0F;

	return (a + b);
}

static uint8_t Bin_to_BCD(uint8_t val)
{
	uint8_t a, b;

	a = (val / 10) << 4;
	b = val % 10;

	return (a | b);
}
