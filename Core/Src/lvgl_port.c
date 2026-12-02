/**
 * @file    lvgl_port.c
 * @brief   LVGL display and input driver for the ILI9488 + ILI2130 shield.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#include "lvgl_port.h"
#include "ili9488.h"

/** Partial render buffer, RGB565. */
static uint16_t draw_buf[LVGL_PORT_HOR_RES * LVGL_PORT_BUF_LINES] __attribute__((aligned(4)));

static I2C_HandleTypeDef *touch_i2c;
static ILI2130_Touch_t touch_last;
static volatile uint8_t touch_irq = 0U;
static uint8_t touch_report_new = 0U;

static void flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint16_t w = (uint16_t)lv_area_get_width(area);
    uint16_t h = (uint16_t)lv_area_get_height(area);

    ili9488_DrawRGBImage((uint16_t)area->x1, (uint16_t)area->y1, w, h, (const uint16_t *)px_map);

    lv_display_flush_ready(disp);
}

static void touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;

    if (touch_irq != 0U)
    {
        touch_irq = 0U;

        if (ILI2130_Read(touch_i2c, &touch_last) == HAL_OK)
        {
            touch_report_new = 1U;
        }
    }

    /* Keep the last position on release, LVGL expects it */
    if (touch_last.touched != 0U)
    {
        data->point.x = (int32_t)touch_last.x;
        data->point.y = (int32_t)touch_last.y;
        data->state = LV_INDEV_STATE_PRESSED;
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

lv_display_t *LvglPort_Init(I2C_HandleTypeDef *hi2c)
{
    lv_display_t *disp;
    lv_indev_t *indev;

    touch_i2c = hi2c;

    lv_init();
    lv_tick_set_cb(HAL_GetTick);

    disp = lv_display_create(LVGL_PORT_HOR_RES, LVGL_PORT_VER_RES);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    lv_display_set_flush_cb(disp, flush_cb);
    lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

    indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, touch_read_cb);
    lv_indev_set_display(indev, disp);

    return disp;
}

void LvglPort_TouchIrq(void)
{
    touch_irq = 1U;
}

uint8_t LvglPort_TakeTouchReport(ILI2130_Touch_t *touch)
{
    if (touch_report_new == 0U)
    {
        return 0U;
    }

    *touch = touch_last;
    touch_report_new = 0U;
    return 1U;
}
