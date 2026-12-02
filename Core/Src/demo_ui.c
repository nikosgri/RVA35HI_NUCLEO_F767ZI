/**
 * @file    demo_ui.c
 * @brief   LVGL screen of the board bring-up demo.
 *
 * Layout (480 x 320, landscape):
 *  - title bar
 *  - left card: flash, filesystem, LCD and touch information
 *  - right card: backlight slider, colour button and live touch position
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#include "demo_ui.h"
#include "lvgl.h"

#define UI_PAD              10
#define UI_TITLE_H          44
#define UI_BACKLIGHT_MIN    10
#define UI_BACKLIGHT_MAX    100

static lv_obj_t *touch_label;
static lv_obj_t *backlight_value;
static DemoUI_BacklightCb_t backlight_cb;
static uint32_t bg_index = 0U;

/** Screen background colours cycled by the button. */
static const uint32_t bg_colors[] =
{
    0x15171A, /* graphite */
    0x0D2B45, /* navy     */
    0x0F3D3E, /* teal     */
    0x2E1A47, /* purple   */
    0x4A1C1C, /* maroon   */
};

static lv_obj_t *create_card(lv_obj_t *parent, const char *title)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(card, UI_PAD, 0);
    lv_obj_set_style_pad_row(card, 8, 0);
    lv_obj_remove_flag(card, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *label = lv_label_create(card);
    lv_label_set_text(label, title);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);

    return card;
}

static void add_info_line(lv_obj_t *card, const char *name, const char *value)
{
    lv_obj_t *label = lv_label_create(card);
    lv_label_set_text_fmt(label, "%s  #8fd3ff %s#", name, value);
    lv_label_set_recolor(label, true);
}

static void slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target_obj(e);
    int32_t value = lv_slider_get_value(slider);

    lv_label_set_text_fmt(backlight_value, "%d %%", (int)value);

    if (backlight_cb != NULL)
    {
        backlight_cb((uint8_t)value);
    }
}

static void color_btn_event_cb(lv_event_t *e)
{
    (void)e;

    bg_index = (bg_index + 1U) % (sizeof(bg_colors) / sizeof(bg_colors[0]));
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(bg_colors[bg_index]), 0);
}

static void create_info_card(lv_obj_t *parent, const DemoUI_Info_t *info)
{
    char buf[32];
    lv_obj_t *card = create_card(parent, "Board");

    if (info->flash_ok)
    {
        lv_snprintf(buf, sizeof(buf), "%02X %02X %02X",
                    info->flash_id[0], info->flash_id[1], info->flash_id[2]);
    }
    else
    {
        lv_snprintf(buf, sizeof(buf), "not found");
    }
    add_info_line(card, "Flash JEDEC", buf);

    if (info->fs_ok)
    {
        lv_snprintf(buf, sizeof(buf), "%lu", (unsigned long)info->boot_count);
    }
    else
    {
        lv_snprintf(buf, sizeof(buf), "not mounted");
    }
    add_info_line(card, "Boot count", buf);

    lv_snprintf(buf, sizeof(buf), "%02X %02X %02X",
                info->lcd_id[0], info->lcd_id[1], info->lcd_id[2]);
    add_info_line(card, "LCD ID", buf);

    add_info_line(card, "Touch", info->touch_ok ? "ILI2130 @ 0x41" : "not found");
    add_info_line(card, "MCU", "STM32F767ZI");
}

static void create_control_card(lv_obj_t *parent)
{
    lv_obj_t *card = create_card(parent, "Controls");

    /* Backlight */
    lv_obj_t *row = lv_obj_create(card);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *label = lv_label_create(row);
    lv_label_set_text(label, "Backlight");

    backlight_value = lv_label_create(row);
    lv_label_set_text_fmt(backlight_value, "%d %%", UI_BACKLIGHT_MAX);

    lv_obj_t *slider = lv_slider_create(card);
    lv_obj_set_width(slider, LV_PCT(95));
    lv_slider_set_range(slider, UI_BACKLIGHT_MIN, UI_BACKLIGHT_MAX);
    lv_slider_set_value(slider, UI_BACKLIGHT_MAX, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* Background colour */
    lv_obj_t *btn = lv_button_create(card);
    lv_obj_set_width(btn, LV_PCT(100));
    lv_obj_add_event_cb(btn, color_btn_event_cb, LV_EVENT_CLICKED, NULL);

    label = lv_label_create(btn);
    lv_label_set_text(label, LV_SYMBOL_REFRESH "  Change colour");
    lv_obj_center(label);

    /* Touch position */
    touch_label = lv_label_create(card);
    lv_label_set_text(touch_label, "Touch: -");
}

void DemoUI_Create(const DemoUI_Info_t *info, DemoUI_BacklightCb_t cb)
{
    lv_obj_t *scr = lv_screen_active();
    int32_t card_w = (LV_HOR_RES - (3 * UI_PAD)) / 2;
    int32_t card_h = LV_VER_RES - UI_TITLE_H - (2 * UI_PAD);

    backlight_cb = cb;

    lv_obj_set_style_bg_color(scr, lv_color_hex(bg_colors[0]), 0);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title = lv_label_create(scr);
    lv_label_set_text(title, "RVA35HI-NUC144A  +  NUCLEO-F767ZI");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 12);

    lv_obj_t *left = lv_obj_create(scr);
    lv_obj_remove_style_all(left);
    lv_obj_set_size(left, card_w, card_h);
    lv_obj_align(left, LV_ALIGN_TOP_LEFT, UI_PAD, UI_TITLE_H);
    create_info_card(left, info);
    lv_obj_set_size(lv_obj_get_child(left, 0), LV_PCT(100), LV_PCT(100));

    lv_obj_t *right = lv_obj_create(scr);
    lv_obj_remove_style_all(right);
    lv_obj_set_size(right, card_w, card_h);
    lv_obj_align(right, LV_ALIGN_TOP_RIGHT, -UI_PAD, UI_TITLE_H);
    create_control_card(right);
    lv_obj_set_size(lv_obj_get_child(right, 0), LV_PCT(100), LV_PCT(100));
}

void DemoUI_SetTouch(uint16_t x, uint16_t y, uint8_t pressed)
{
    if (touch_label == NULL)
    {
        return;
    }

    if (pressed)
    {
        lv_label_set_text_fmt(touch_label, "Touch: x=%u  y=%u", (unsigned)x, (unsigned)y);
    }
    else
    {
        lv_label_set_text(touch_label, "Touch: released");
    }
}
