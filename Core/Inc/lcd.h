/*
 * lcd.h
 *
 *  Created on: Dec 2, 2026
 *      Author: ngrig
 */

#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "lib_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Generic LCD driver function table expected by ili9488.c */
typedef struct
{
  void     (*Init)(void);
  uint32_t (*ReadID)(void);
  void     (*DisplayOn)(void);
  void     (*DisplayOff)(void);
  void     (*SetCursor)(uint16_t Xpos, uint16_t Ypos);
  void     (*WritePixel)(uint16_t Xpos, uint16_t Ypos, uint16_t RGB_Code);
  uint16_t (*ReadPixel)(uint16_t Xpos, uint16_t Ypos);
  void     (*SetDisplayWindow)(uint16_t Xpos, uint16_t Ypos, uint16_t Width, uint16_t Height);
  void     (*DrawHLine)(uint16_t RGBCode, uint16_t Xpos, uint16_t Ypos, uint16_t Length);
  void     (*DrawVLine)(uint16_t RGBCode, uint16_t Xpos, uint16_t Ypos, uint16_t Length);
  uint16_t (*GetLcdPixelWidth)(void);
  uint16_t (*GetLcdPixelHeight)(void);
  void     (*DrawBitmap)(uint16_t Xpos, uint16_t Ypos, const uint8_t *pbmp);
  void     (*DrawRGBImage)(uint16_t Xpos, uint16_t Ypos, uint16_t Xsize, uint16_t Ysize, const uint16_t *pData);
  void     (*FillRect)(uint16_t Xpos, uint16_t Ypos, uint16_t Xsize, uint16_t Ysize, uint16_t RGBCode);
  void     (*ReadRGBImage)(uint16_t Xpos, uint16_t Ypos, uint16_t Xsize, uint16_t Ysize, uint16_t *pData);
  void     (*Scroll)(int16_t Scroll, uint16_t TopFix, uint16_t BottonFix);
  void     (*UserCommand)(uint16_t Command, uint8_t *pData, uint32_t Size, uint8_t Mode);
} LCD_DrvTypeDef;

#ifdef __cplusplus
}
#endif

#endif /* INC_LCD_H_ */
