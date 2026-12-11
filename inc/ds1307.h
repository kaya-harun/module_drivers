/**
 * \file	ds1307.h
 * \date	11.12.2026
 * \brief	ds1307 (RTC) module driver header.
 */

#include "stm32f401re.h"
#include <stdint.h>

/**
 * \brief Module initialization API.
 *
 * \details Enables clock module.
 *
 * \param handle Pointer to the I2C handler used with the module.
 */
void DS1307_Init(I2C_Handle *handle);

/**
 * \brief Module deinitialization API.
 *
 * \details Disables clock module.
 *
 * \param handle Pointer to the I2C handler used with the module.
 */
void DS1307_DeInit(I2C_Handle *handle);
