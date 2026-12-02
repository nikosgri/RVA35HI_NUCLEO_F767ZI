/**
 * @file    dio5662.c
 * @brief   Backlight control through the DIO5662 LED driver (PWM dimming).
 *
 * @author  ngrig
 * @date    Dec 1, 2026
 */

#include "dio5662.h"

/** Timer period for 20 kHz PWM (the datasheet recommends more than 10 kHz). */
#define LED_PWM_MAX 4800U

DIO5662_status dio5662_init(TIM_HandleTypeDef *htim, uint32_t Channel)
{
	if (HAL_TIM_PWM_Start(htim, Channel) != HAL_OK)
	{
		return DIO_ERR;
	}

	return DIO_OK;
}

void dio5662_set_brightness(TIM_HandleTypeDef *htim, uint32_t Channel, uint8_t brightness)
{
	if (brightness > 100U)
	{
		brightness = 100U;
	}

	uint32_t pulse = (LED_PWM_MAX * brightness) / 100U;

	__HAL_TIM_SET_COMPARE(htim, Channel, pulse);
}

void dio5662_off(TIM_HandleTypeDef *htim, uint32_t Channel)
{
	dio5662_set_brightness(htim, Channel, 0U);
}
