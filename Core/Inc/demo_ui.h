/**
 * @file    demo_ui.h
 * @brief   LVGL screen of the board bring-up demo.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_DEMO_UI_H_
#define INC_DEMO_UI_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief Board information shown on the screen.
 */
typedef struct
{
    uint8_t  flash_id[3];   /**< JEDEC ID of the external flash. */
    uint8_t  flash_ok;      /**< 1 if the JEDEC ID could be read. */
    uint32_t boot_count;    /**< Boot counter stored in LittleFS. */
    uint8_t  fs_ok;         /**< 1 if LittleFS is mounted. */
    uint8_t  lcd_id[3];     /**< ILI9488 RDDID bytes. */
    uint8_t  touch_ok;      /**< 1 if the ILI2130 answered on I2C. */
} DemoUI_Info_t;

/**
 * @brief Called when the backlight slider moves.
 * @param percent New backlight level, 10..100.
 */
typedef void (*DemoUI_BacklightCb_t)(uint8_t percent);

/**
 * @brief  Build the demo screen and load it.
 * @param  info         Board information to display.
 * @param  backlight_cb Called on slider changes, may be NULL.
 */
void DemoUI_Create(const DemoUI_Info_t *info, DemoUI_BacklightCb_t backlight_cb);

/**
 * @brief  Update the touch coordinates label.
 * @param  x       X in display coordinates.
 * @param  y       Y in display coordinates.
 * @param  pressed 1 while the panel is touched.
 */
void DemoUI_SetTouch(uint16_t x, uint16_t y, uint8_t pressed);

#ifdef __cplusplus
}
#endif

#endif /* INC_DEMO_UI_H_ */
