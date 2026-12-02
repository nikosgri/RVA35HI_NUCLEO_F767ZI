/**
 * @file    lcd_io.h
 * @brief   Low-level I/O layer between the ILI9488 driver and the FMC bus.
 *
 * The panel is wired as an 8-bit 8080 parallel interface on FMC bank 1 (NE1),
 * with A20 used as the register select (D/CX) line.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#ifndef INC_LCD_IO_H_
#define INC_LCD_IO_H_

#include "lcd.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Reset the panel through its RESET pin. */
void     LCD_IO_Init(void);

/** @brief Blocking delay used by the ILI9488 driver, in milliseconds. */
void     LCD_Delay(uint32_t Delay);

/** @brief Backlight hook required by the driver (backlight is handled by dio5662). */
void     LCD_IO_Bl_OnOff(uint8_t OnOff);

/** @brief Write a command followed by @p Size data bytes. */
void     LCD_IO_WriteCmd8MultipleData8(uint8_t Cmd, const uint8_t *pData, uint32_t Size);

/** @brief Write a command followed by @p Size 16-bit words, MSB first. */
void     LCD_IO_WriteCmd8MultipleData16(uint8_t Cmd, const void *pData, uint32_t Size);

/** @brief Write a command followed by @p Size copies of one 16-bit colour. */
void     LCD_IO_WriteCmd8DataFill16(uint8_t Cmd, uint16_t Color, uint32_t Size);

/** @brief Write a command, discard @p DummySize bytes and read @p Size bytes. */
void     LCD_IO_ReadCmd8MultipleData8(uint8_t Cmd, uint8_t *pData, uint32_t Size, uint8_t DummySize);

/** @brief Write a command, discard @p DummySize bytes and read @p Size 16-bit words. */
void     LCD_IO_ReadCmd8MultipleData16(uint8_t Cmd, void *pData, uint32_t Size, uint8_t DummySize);

#ifdef __cplusplus
}
#endif

#endif /* INC_LCD_IO_H_ */
