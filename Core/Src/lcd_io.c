/**
 * @file    lcd_io.c
 * @brief   Low-level I/O layer between the ILI9488 driver and the FMC bus.
 *
 * @author  ngrig
 * @date    Dec 2, 2026
 */

#include "lcd_io.h"

extern SRAM_HandleTypeDef hsram1;

/** @brief Pulse the panel RESET line and wait for the controller to start. */
static void LCD_HardReset(void)
{
  __HAL_RCC_GPIOE_CLK_ENABLE();

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = LCD_RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_RESET_GPIO_Port, &GPIO_InitStruct);

  HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET);
  HAL_Delay(20);
  HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_SET);
  HAL_Delay(120);
}

void LCD_IO_Init(void)
{
  LCD_HardReset();
}

void LCD_Delay(uint32_t Delay)
{
  HAL_Delay(Delay);
}

void LCD_IO_Bl_OnOff(uint8_t OnOff)
{
  (void)OnOff;
}

void LCD_IO_WriteCmd8MultipleData8(uint8_t Cmd, const uint8_t *pData, uint32_t Size)
{
  LCD_CMD_REG = Cmd;
  __DSB();

  if ((pData == NULL) || (Size == 0U))
  {
    return;
  }

  for (uint32_t i = 0U; i < Size; i++)
  {
    LCD_DATA_REG = pData[i];
  }
  __DSB();
}

void LCD_IO_WriteCmd8MultipleData16(uint8_t Cmd, const void *pData, uint32_t Size)
{
  LCD_CMD_REG = Cmd;
  __DSB();

  if ((pData == NULL) || (Size == 0U))
  {
    return;
  }

  const uint16_t *src = (const uint16_t *)pData;
  for (uint32_t i = 0U; i < Size; i++)
  {
    uint16_t px = src[i];
    LCD_DATA_REG = (uint8_t)(px >> 8);
    LCD_DATA_REG = (uint8_t)(px & 0xFFU);
  }
  __DSB();
}

void LCD_IO_WriteCmd8DataFill16(uint8_t Cmd, uint16_t Color, uint32_t Size)
{
  LCD_CMD_REG = Cmd;
  __DSB();

  if (Size == 0U)
  {
    return;
  }

  uint8_t hi = (uint8_t)(Color >> 8);
  uint8_t lo = (uint8_t)(Color & 0xFFU);

  for (uint32_t i = 0U; i < Size; i++)
  {
    LCD_DATA_REG = hi;
    LCD_DATA_REG = lo;
  }
  __DSB();
}

void LCD_IO_ReadCmd8MultipleData8(uint8_t Cmd, uint8_t *pData, uint32_t Size, uint8_t DummySize)
{
  LCD_CMD_REG = Cmd;
  __DSB();

  for (uint8_t d = 0U; d < DummySize; d++)
  {
    volatile uint8_t dummy = LCD_DATA_REG;
    (void)dummy;
  }

  if ((pData == NULL) || (Size == 0U))
  {
    return;
  }

  for (uint32_t i = 0U; i < Size; i++)
  {
    pData[i] = LCD_DATA_REG;
  }
}

void LCD_IO_ReadCmd8MultipleData16(uint8_t Cmd, void *pData, uint32_t Size, uint8_t DummySize)
{
  LCD_CMD_REG = Cmd;
  __DSB();

  for (uint8_t d = 0U; d < DummySize; d++)
  {
    volatile uint8_t dummy = LCD_DATA_REG;
    (void)dummy;
  }

  if ((pData == NULL) || (Size == 0U))
  {
    return;
  }

  uint16_t *dst = (uint16_t *)pData;
  for (uint32_t i = 0U; i < Size; i++)
  {
    uint8_t hi = LCD_DATA_REG;
    uint8_t lo = LCD_DATA_REG;
    dst[i] = (uint16_t)(((uint16_t)hi << 8) | lo);
  }
}
