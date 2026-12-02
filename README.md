# RVA35HI-NUC144A on NUCLEO-F767ZI

Bring-up demo for the Riverdi **RVA35HI-NUC144A** 3.5" display shield on an
ST **NUCLEO-F767ZI** board. The project shows that every part of the shield
is working:

- **Display**: ILI9488 controller over the FMC 8-bit parallel bus, 480 x 320, RGB565
- **Touch**: ILI2130 capacitive controller over I2C, interrupt driven
- **External flash**: 64 Mbit NOR flash over QUADSPI with a LittleFS filesystem
- **Backlight**: PWM dimming through the DIO5662 LED driver
- **USB**: CDC virtual COM port on the NUCLEO user USB connector
- **GUI**: LVGL 9.5 with a small touch screen showing the board status

The firmware runs on FreeRTOS (CMSIS-RTOS v2) and is built with STM32CubeIDE.

## What the demo does

1. Reads the JEDEC ID of the external flash.
2. Mounts LittleFS (formats the flash on first boot) and increments a boot
   counter stored in a file, so you can see that data survives a reset.
3. Initialises the ILI9488, prints its ID and shows a red/green/blue sweep
   drawn directly through the driver.
4. Checks that the touch controller answers on I2C.
5. Starts LVGL and shows a screen with the results of the checks above, a
   backlight slider, a button that changes the background colour and the
   live touch position. Every touch report is also printed on the debug UART.
6. Echoes anything sent to the USB COM port back as `ECHO: <text>`.

## Hardware

| Item | Part |
|------|------|
| MCU board | NUCLEO-F767ZI (STM32F767ZIT6) |
| Display shield | Riverdi RVA35HI-NUC144A |
| LCD controller | ILI9488, 320 x 480 native, used in landscape |
| Touch controller | ILI2130, I2C address 0x41 |
| External flash | Winbond W25Q64JV, 8 MB |

Plug the shield onto the NUCLEO morpho connectors. Two USB cables are needed:

- **CN1 (ST-LINK)**: power, programming and the debug UART (USART3, 115200 8N1)
- **CN13 (USB USER)**: the CDC virtual COM port

## Pin mapping

| Function | Signal | MCU pin | Peripheral |
|----------|--------|---------|------------|
| LCD | CS | PD7 | FMC_NE1 |
| LCD | WR | PD5 | FMC_NWE |
| LCD | RD | PD4 | FMC_NOE |
| LCD | RS (D/CX) | PE4 | FMC_A20 |
| LCD | D0..D3 | PD14, PD15, PD0, PD1 | FMC_D0..D3 |
| LCD | D4..D7 | PE7, PE8, PE9, PE10 | FMC_D4..D7 |
| LCD | RESET | PE11 | GPIO |
| Backlight | PWM | PB8 | TIM10_CH1, 20 kHz |
| Touch | SDA / SCL | PF0 / PF1 | I2C2 |
| Touch | INT | PE5 | EXTI, falling edge |
| Touch | RESET | PE6 | GPIO |
| Flash | CLK / CS | PB2 / PB6 | QUADSPI |
| Flash | IO0..IO3 | PD11, PD12, PE2, PD13 | QUADSPI_BK1 |
| USB | DM / DP / VBUS | PA11 / PA12 / PA9 | USB_OTG_FS |
| Debug UART | TX / RX | PD8 / PD9 | USART3 (ST-LINK VCP) |

## Building and flashing

1. Get LVGL v9.5.0 into `Middlewares/Third_Party/LVGL/lvgl`, either by
   cloning this repository with `--recursive` or by extracting the
   [v9.5.0 release](https://github.com/lvgl/lvgl/releases/tag/v9.5.0) there.
2. Open the folder as a project in STM32CubeIDE (File > Import > Existing
   Projects into Workspace).
3. Build the Debug configuration.
4. Flash through the on-board ST-LINK (Run > Debug or Run).

The `.ioc` file is included, so the project can be regenerated with
STM32CubeMX. User code lives in the `USER CODE` sections and in separate
files, so it is kept on regeneration.

LVGL is built from `Middlewares/Third_Party/LVGL/lvgl/src` only. The project
adds `LV_CONF_INCLUDE_SIMPLE` and the LVGL include path, and excludes the
LVGL `demos`, `examples`, `tests`, `docs` and other non-source folders from
the build. The configuration is in `Core/Inc/lv_conf.h`.

## Expected output

Debug UART (ST-LINK COM port, 115200 baud):

```
--- RVA35HI-NUC144A + NUCLEO-F767ZI demo ---
Flash JEDEC ID   : EF 40 17
LittleFS         : mounted, boot count 1
LittleFS usage   : 3 of 2048 blocks
LCD ID (RDDID)   : 14 80 26
LCD resolution   : 480 x 320
Touch ILI2130    : found at 0x41
Ready: use the touch screen, open the USB COM port to test echo.
```

The boot count increases by one on every reset.

USB COM port (any baud rate, the setting is ignored by CDC):

```
> Hello World
ECHO: Hello World
```

## Device information

Values read back from the hardware by this demo.

### External flash, JEDEC ID (command 0x9F)

| Byte | Value | Meaning |
|------|-------|---------|
| 0 | 0xEF | Manufacturer: Winbond |
| 1 | 0x40 | Memory type: W25Q64JV-IQ/JQ |
| 2 | 0x17 | Capacity: 2^23 bytes = 64 Mbit |

`W25Q_Init()` refuses to continue if the manufacturer or capacity byte does
not match, so a missing or different chip is reported instead of silently
reading 0xFF.

### LCD controller ID (command 0x04, RDDID)

| Byte | Value | Meaning |
|------|-------|---------|
| 1 | 0x14 | ID1, module manufacturer |
| 2 | 0x80 | ID2, module/driver version |
| 3 | 0x26 | ID3, module/driver |

Byte 0 of the RDDID response is a dummy read and is discarded by the driver.
The ID is read through the same FMC bus used for drawing, so a correct value
also confirms that the read path (RD, D0..D7) is wired correctly.

### Touch report (ILI2130, 24 bytes)

The controller pulls INT low when a new report is ready. The firmware then
reads 24 bytes from address 0x41. Only the first contact is decoded:

| Byte | Content |
|------|---------|
| 0 | Report ID, always 0x48 |
| 1 | Contact flags, bit 6 (0x40) set while touched |
| 2..3 | X, little-endian (0..479) |
| 4..5 | Y, little-endian (0..319) |
| 6..23 | Not used by this demo |

On release the controller sends one more report with bit 6 of byte 1
cleared and the last coordinates repeated, so the contact flag, not the
position, tells whether the panel is touched. With the LCD in landscape
orientation (ILI9488 orientation 1) the touch axes match the screen, so
X and Y are used as they are.

Example of one press as printed on the debug UART:

```
Touch x=366 y=149  raw x=366 y=149  id=48 flags=40
  report: 48 40 6E 01 95 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
Touch released
  report: 48 00 6E 01 95 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
```

Here X = 0x016E = 366 and Y = 0x0095 = 149, which is the position of the
"Change colour" button on the demo screen.

## Flash and filesystem

| Parameter | Value |
|-----------|-------|
| Block size | 4096 bytes (one erase sector) |
| Block count | 2048 |
| Program size | 256 bytes (one page) |
| Read size | 16 bytes |
| Access mode | QUADSPI indirect (no memory-mapped reads) |

Reads use the Fast Read Quad I/O command (0xEB) and writes use Quad Input
Page Program (0x32).

## LVGL port

| Item | Setting |
|------|---------|
| Version | 9.5.0 |
| Colour format | RGB565 |
| Render mode | Partial, one buffer of 480 x 40 pixels (38.4 KB) |
| Flush | `ili9488_DrawRGBImage()` over FMC |
| Input | ILI2130, read only after its INT line fires |
| Tick | `HAL_GetTick()` |
| Memory | C library `malloc` (thread-safe newlib locks) |
| OS | LVGL runs in the default FreeRTOS task only |

## Project layout

```
Core/Src/main.c          Demo task and board start-up
Core/Src/lvgl_port.c     LVGL display and touch driver
Core/Src/demo_ui.c       LVGL demo screen
Core/Inc/lv_conf.h       LVGL configuration
Core/Src/ili2130.c       Touch controller driver
Core/Src/ili9488.c       LCD controller driver
Core/Src/lcd_io.c        FMC access layer for the LCD driver
Core/Src/dio5662.c       Backlight PWM
Core/Src/w25q_mem.c      QSPI flash driver
Core/Src/lfs_port.c      LittleFS block device on the QSPI flash
USB_DEVICE/App/          USB CDC device, echo handler in usbd_cdc_if.c
```

## Notes

- The FMC timings in the `.ioc` are conservative, so full-screen redraws are
  visibly slow. They can be tightened once the panel timing is characterised.
- STM32CubeIDE 2.x (GCC 14) prints a linker warning about `crtn.o` and an
  executable stack. It comes from the toolchain startup files and has no
  effect on a Cortex-M target. Adding `-Wl,--no-warn-execstack` to the linker
  flags silences it.
- `malloc` is used by the USB stack from interrupt context. The project uses
  the CubeMX thread-safe newlib locking (strategy 4) to make this safe with
  FreeRTOS.

## Third-party code

| Component | Files | Source | License |
|-----------|-------|--------|---------|
| ILI9488 driver | `ili9488.c/.h`, `lcd.h` | [lib_ili9488](https://github.com/HinsTech-GmbH/lib_ili9488) by HinsTech GmbH (melektron), based on ST's BSP drivers and the IO drivers from [stm32_graphics_display_drivers](https://github.com/RobertoBenjami/stm32_graphics_display_drivers) by Roberto Benjami | See the original repositories |
| W25Q QSPI driver | `w25q_mem.c/.h`, `libs.h` | [STM32-W25Q-QSPI](https://github.com/Crazy-Geeks/STM32-W25Q-QSPI) by Dmitriy Semenov (Crazy_Geeks) | MIT |
| LVGL | `Middlewares/Third_Party/LVGL/lvgl` | [lvgl/lvgl](https://github.com/lvgl/lvgl) v9.5.0 | MIT |
| LittleFS | `lfs.c/.h`, `lfs_util.c/.h` | [littlefs-project/littlefs](https://github.com/littlefs-project/littlefs) | BSD-3-Clause |
| HAL, CMSIS, USB Device library, FreeRTOS | `Drivers/`, `Middlewares/` | STM32CubeF7 by STMicroelectronics | As provided in each folder |

Changes made to the W25Q driver for this board:

- `W25Q_Init()` reads and checks the JEDEC ID instead of the device ID.
- The internal status copy is updated on every status read, so the QE bit is
  only written when it is actually cleared.
- Fast Read Quad I/O (0xEB) sends the mode byte (0xFF) followed by four dummy
  cycles, as the W25Q64JV expects.
- `W25Q_ReadJEDECID()` is implemented.
