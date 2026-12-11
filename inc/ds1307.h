/**
 * \file	ds1307.h
 * \date	11.12.2026
 * \brief	ds1307 (RTC) module driver header.
 */

#include "stm32f401re.h"

/**
 * \brief Days of the week.
 */
typedef enum
{
	DS1307_MONDAY = 1,
	DS1307_TUESDAY = 2,
	DS1307_WEDNESDAY = 3,
	DS1307_THURSDAY = 4,
	DS1307_FRIDAY = 5,
	DS1307_SATURDAY = 6,
	DS1307_SUNDAY = 7,
}DS1307_Day;

/**
 * \brief Time structure.
 */
typedef struct DS1307_Time DS1307_Time;
struct DS1307_Time
{
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	DS1307_Day day;
	uint8_t date;
	uint8_t month;
	uint8_t year;
	uint8_t is_PM;
	uint8_t is_12hr;
};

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

/**
 * \brief Gets time
 *
 * \param handle Pointer to the I2C handler used with the module.
 * \param[out] time Pointer to the \ref DS1307_Time structure
 */
void DS1307_GetTime(I2C_Handle *handle, DS1307_Time *time);

/**
 * \brief Sets time
 *
 * \param handle Pointer to the I2C handler used with the module.
 * \param[in] time Pointer to the \ref DS1307_Time structure
 */
void DS1307_SetTime(I2C_Handle *handle, DS1307_Time *time);
