/**
 * @file    lib_config.h
 * @brief   Board configuration for the ILI9488 driver (interface, orientation,
 *          colour depth) and the FMC addresses used to reach the panel.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_LIB_CONFIG_H_
#define INC_LIB_CONFIG_H_

#include "main.h"
#include <stdint.h>
#include <stddef.h>

/* ILI9488 driver configuration macros */
#define PROJCONF_LCD_ILI9488_INTERFACE     2   /* 2: parallel 8-bit interface */
#define PROJCONF_LCD_ILI9488_ORIENTATION   1   /* 0..3 display orientation */
#define PROJCONF_LCD_CLEAR_ON_INIT         0   /* 0: do not clear on init, 1: clear */
#define PROJCONF_LCD_ILI9488_COLORMODE     0   /* 0: RGB, 1: BGR */
#define PROJCONF_LCD_COLOR_INVERTED        0   /* 0: normal colors, 1: inverted */
#define PROJCONF_LCD_ILI9488_BITDEPTH      16  /* 16: RGB565 */

/* FMC bank 1 (NE1), A20 (PE4) drives the register select line, 8-bit bus.
 * A20 is byte address bit 20, so data accesses are at base + (1 << 20). */
#define FMC_LCD_BASE_ADDR    (0x60000000UL)
#define FMC_LCD_CMD_ADDR     (FMC_LCD_BASE_ADDR)
#define FMC_LCD_DATA_ADDR    (FMC_LCD_BASE_ADDR + (1UL << 20))

#define LCD_CMD_REG                        (*(__IO uint8_t *)FMC_LCD_CMD_ADDR)
#define LCD_DATA_REG                       (*(__IO uint8_t *)FMC_LCD_DATA_ADDR)

/* Panel reset pin, normally defined in main.h by CubeMX */
#ifndef LCD_RESET_Pin
#define LCD_RESET_Pin                      GPIO_PIN_11
#endif
#ifndef LCD_RESET_GPIO_Port
#define LCD_RESET_GPIO_Port                GPIOE
#endif

#endif /* INC_LIB_CONFIG_H_ */
