/**
 * @file    dio5662.h
 * @brief   Backlight control through the DIO5662 LED driver (PWM dimming).
 *
 * @author  ngrig
 * @date    Dec 1, 2026
 */

#ifndef INC_DIO5662_H_
#define INC_DIO5662_H_

#include "main.h"

/**
 * @brief Return codes of the DIO5662 helpers.
 */
typedef enum
{
	DIO_OK = 0,   /**< Operation completed. */
	DIO_ERR       /**< PWM timer could not be started. */
} DIO5662_status;

/**
 * @brief  Start the PWM channel that drives the DIO5662 EN/PWM input.
 * @param  htim    Timer handle configured for PWM.
 * @param  Channel Timer channel connected to the driver.
 * @retval DIO_OK on success, DIO_ERR otherwise.
 */
DIO5662_status dio5662_init(TIM_HandleTypeDef *htim, uint32_t Channel);

/**
 * @brief  Set the backlight level.
 * @param  htim       Timer handle configured for PWM.
 * @param  Channel    Timer channel connected to the driver.
 * @param  brightness Level in percent, values above 100 are clamped.
 */
void dio5662_set_brightness(TIM_HandleTypeDef *htim, uint32_t Channel, uint8_t brightness);

/**
 * @brief  Turn the backlight off (0 % duty cycle).
 * @param  htim    Timer handle configured for PWM.
 * @param  Channel Timer channel connected to the driver.
 */
void dio5662_off(TIM_HandleTypeDef *htim, uint32_t Channel);

#endif /* INC_DIO5662_H_ */
