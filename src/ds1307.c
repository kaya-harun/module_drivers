#include "ds1307.h"

#define SLV_ADDR	0x68

static void Transfer(I2C_Handle *handle, uint8_t *data, uint32_t size);
static void Receive(I2C_Handle *handle, uint8_t reg, uint8_t *data, uint32_t size);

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

static void Transfer(I2C_Handle *handle, uint8_t *data, uint32_t size)
{
	I2C_Transfer_Pol(handle, data, size, SLV_ADDR);
}
static void Receive(I2C_Handle *handle, uint8_t reg, uint8_t *data, uint32_t size)
{
	I2C_Transfer_Pol(handle, &reg, 1, SLV_ADDR);
	I2C_Receive_Pol(handle ,data, size, SLV_ADDR);
}
