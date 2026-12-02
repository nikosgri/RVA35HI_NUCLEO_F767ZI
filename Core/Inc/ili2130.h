/**
 * @file    ili2130.h
 * @brief   Minimal driver for the ILI2130 capacitive touch controller.
 *
 * The controller is polled over I2C after its INT line goes low. Only the
 * first contact of the report is decoded, which is enough for single-touch
 * use.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_ILI2130_H_
#define INC_ILI2130_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/** 7-bit I2C address of the ILI2130. */
#define ILI2130_I2C_ADDR        0x41U

/** Length of one touch report in bytes. */
#define ILI2130_REPORT_LEN      24U

/** Bit in report byte 1 that is set while a finger touches the panel. */
#define ILI2130_FLAG_CONTACT    0x40U

/** Panel resolution in landscape orientation. */
#define ILI2130_MAX_X           480U
#define ILI2130_MAX_Y           320U

/**
 * @brief Decoded touch sample.
 */
typedef struct
{
    uint8_t  raw[ILI2130_REPORT_LEN]; /**< Report exactly as read from the controller. */
    uint8_t  status;                  /**< Report byte 0, report ID (0x48). */
    uint8_t  flags;                   /**< Report byte 1, bit 6 = contact. */
    uint16_t raw_x;                   /**< Bytes 2..3, little-endian. */
    uint16_t raw_y;                   /**< Bytes 4..5, little-endian. */
    uint16_t x;                       /**< X in display coordinates. */
    uint16_t y;                       /**< Y in display coordinates. */
    uint8_t  touched;                 /**< 1 while a valid contact is reported. */
} ILI2130_Touch_t;

/**
 * @brief  Check that the controller answers on the bus.
 * @param  hi2c I2C handle the controller is connected to.
 * @retval HAL_OK if the device acknowledged its address.
 */
HAL_StatusTypeDef ILI2130_IsReady(I2C_HandleTypeDef *hi2c);

/**
 * @brief  Read and decode one touch report.
 * @param  hi2c  I2C handle the controller is connected to.
 * @param  touch Output sample. @c touch->touched is cleared when the
 *               contact bit is not set or the coordinates are out of range.
 * @retval HAL status of the I2C transfer.
 */
HAL_StatusTypeDef ILI2130_Read(I2C_HandleTypeDef *hi2c, ILI2130_Touch_t *touch);

#ifdef __cplusplus
}
#endif

#endif /* INC_ILI2130_H_ */
