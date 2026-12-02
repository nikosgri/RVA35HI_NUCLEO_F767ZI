/**
 * @file    ili2130.c
 * @brief   Minimal driver for the ILI2130 capacitive touch controller.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#include "ili2130.h"
#include <string.h>

#define ILI2130_I2C_TIMEOUT_MS  100U

HAL_StatusTypeDef ILI2130_IsReady(I2C_HandleTypeDef *hi2c)
{
    return HAL_I2C_IsDeviceReady(hi2c, (uint16_t)(ILI2130_I2C_ADDR << 1), 2U, ILI2130_I2C_TIMEOUT_MS);
}

HAL_StatusTypeDef ILI2130_Read(I2C_HandleTypeDef *hi2c, ILI2130_Touch_t *touch)
{
    HAL_StatusTypeDef st;

    if ((hi2c == NULL) || (touch == NULL))
    {
        return HAL_ERROR;
    }

    memset(touch->raw, 0, sizeof(touch->raw));

    st = HAL_I2C_Master_Receive(hi2c, (uint16_t)(ILI2130_I2C_ADDR << 1),
                                touch->raw, sizeof(touch->raw), ILI2130_I2C_TIMEOUT_MS);
    if (st != HAL_OK)
    {
        touch->touched = 0U;
        return st;
    }

    touch->status = touch->raw[0];
    touch->flags  = touch->raw[1];
    touch->raw_x  = (uint16_t)(((uint16_t)touch->raw[3] << 8) | touch->raw[2]);
    touch->raw_y  = (uint16_t)(((uint16_t)touch->raw[5] << 8) | touch->raw[4]);

    /* On release the controller clears the contact bit but repeats the last
     * coordinates, so the flag decides the state, not the position */
    if (((touch->flags & ILI2130_FLAG_CONTACT) == 0U) ||
        (touch->raw_x >= ILI2130_MAX_X) ||
        (touch->raw_y >= ILI2130_MAX_Y))
    {
        touch->touched = 0U;
        touch->x = 0U;
        touch->y = 0U;
        return HAL_OK;
    }

    /* Touch axes match the LCD in landscape orientation (ILI9488 orientation 1) */
    touch->touched = 1U;
    touch->x = touch->raw_x;
    touch->y = touch->raw_y;

    return HAL_OK;
}
