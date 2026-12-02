/**
 * @file    lvgl_port.h
 * @brief   LVGL display and input driver for the ILI9488 + ILI2130 shield.
 *
 * Rendering uses one partial buffer in internal RAM. Flushing goes through
 * the ILI9488 driver over FMC, touch input is read from the ILI2130 only
 * after its INT line has fired.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_LVGL_PORT_H_
#define INC_LVGL_PORT_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "lvgl.h"
#include "ili2130.h"

/** Display resolution in landscape orientation. */
#define LVGL_PORT_HOR_RES       480U
#define LVGL_PORT_VER_RES       320U

/** Number of display lines rendered per flush. */
#define LVGL_PORT_BUF_LINES     40U

/**
 * @brief  Initialise LVGL, register the display and the touch input.
 *
 * The ILI9488 must already be initialised.
 *
 * @param  hi2c I2C handle of the touch controller.
 * @retval Pointer to the created display.
 */
lv_display_t *LvglPort_Init(I2C_HandleTypeDef *hi2c);

/**
 * @brief  Signal that the touch controller has a new report.
 *
 * Safe to call from interrupt context.
 */
void LvglPort_TouchIrq(void);

/**
 * @brief  Fetch the last touch report if a new one was read since the
 *         previous call.
 * @param  touch Destination for the report.
 * @retval 1 if a new report was copied, 0 otherwise.
 */
uint8_t LvglPort_TakeTouchReport(ILI2130_Touch_t *touch);

#ifdef __cplusplus
}
#endif

#endif /* INC_LVGL_PORT_H_ */
