# STM32F767ZI Embedded GUI Platform

### Riverdi RVA35HI + FMC + QSPI Flash + LittleFS + FreeRTOS + LVGL 9.5

Bring-up and integration demo for the **Riverdi RVA35HI-NUC144A** 3.5" display shield running on the **ST NUCLEO-F767ZI** development board.

The project demonstrates the integration and operation of all major hardware components on the display shield:

- **Display:** ILI9488 LCD controller over an 8-bit FMC parallel interface, 480 × 320, RGB565.
- **Touch:** ILI2130 capacitive touch controller over I2C, interrupt-driven.
- **External flash:** 64-Mbit Winbond NOR flash over QUADSPI, with a LittleFS filesystem.
- **Backlight:** PWM brightness control through the DIO5662 LED driver.
- **USB:** USB CDC virtual COM port through the NUCLEO user USB connector.
- **GUI:** LVGL 9.5 with a touch-enabled interface displaying hardware and system status.

The firmware runs on **FreeRTOS (CMSIS-RTOS v2)** and is developed using **STM32CubeIDE**.

## What the Demo Does

1. Reads and verifies the JEDEC ID of the external QSPI flash.
2. Mounts the LittleFS filesystem (formats the flash on first boot) and increments a boot counter stored in a file, demonstrating persistent storage across resets.
3. Initializes the ILI9488 LCD controller, reads its ID and performs a red/green/blue color sweep directly through the LCD driver.
4. Checks the I2C communication with the ILI2130 capacitive touch controller.
5. Initializes LVGL and displays a GUI with:
   - Hardware initialization and status information.
   - Backlight brightness slider.
   - Button for changing the screen background color.
   - Live touch coordinates.
   
   Every touch report is also printed on the debug UART.
6. Echoes data received through the USB CDC virtual COM port using the `ECHO: <text>` format.

## Hardware

| Item | Part |
|------|------|
| MCU board | NUCLEO-F767ZI (STM32F767ZIT6) |
| Display shield | Riverdi RVA35HI-NUC144A |
| LCD controller | ILI9488, 320 × 480 native, used in landscape orientation |
| Touch controller | ILI2130, I2C address 0x41 |
| External flash | Winbond W25Q64JV, 8 MB |

Connect the display shield to the NUCLEO morpho connectors.

Two USB cables are required:

- **CN1 (ST-LINK):** Power, programming and debug UART (USART3, 115200 8N1).
- **CN13 (USB USER):** USB CDC virtual COM port.

## Pin Mapping

| Function | Signal | MCU Pin | Peripheral |
|----------|--------|---------|------------|
| LCD | CS | PD7 | FMC_NE1 |
| LCD | WR | PD5 | FMC_NWE |
| LCD | RD | PD4 | FMC_NOE |
| LCD | RS (D/CX) | PE4 | FMC_A20 |
| LCD | D0–D3 | PD14, PD15, PD0, PD1 | FMC_D0–D3 |
| LCD | D4–D7 | PE7, PE8, PE9, PE10 | FMC_D4–D7 |
| LCD | RESET | PE11 | GPIO |
| Backlight | PWM | PB8 | TIM10_CH1, 20 kHz |
| Touch | SDA / SCL | PF0 / PF1 | I2C2 |
| Touch | INT | PE5 | EXTI, falling edge |
| Touch | RESET | PE6 | GPIO |
| Flash | CLK / CS | PB2 / PB6 | QUADSPI |
| Flash | IO0–IO3 | PD11, PD12, PE2, PD13 | QUADSPI_BK1 |
| USB | DM / DP / VBUS | PA11 / PA12 / PA9 | USB_OTG_FS |
| Debug UART | TX / RX | PD8 / PD9 | USART3 (ST-LINK VCP) |

## Building and Flashing

1. Make sure LVGL v9.5.0 is available in `Middlewares/Third_Party/LVGL/lvgl`. This can be done by cloning the repository with `--recursive` or by extracting the [LVGL v9.5.0 release](https://github.com/lvgl/lvgl/releases/tag/v9.5.0) into that directory.
2. Open STM32CubeIDE and import the project using **File → Import → Existing Projects into Workspace**.
3. Select the **Debug** configuration and build the project.
4. Flash the firmware using the onboard ST-LINK through **Run → Debug** or **Run**.

The STM32CubeMX `.ioc` configuration file is included, allowing the project to be regenerated.

Application code is placed in the `USER CODE` sections and separate source files to preserve custom implementations during code regeneration.

### LVGL Build Configuration

LVGL is built directly from:

`Middlewares/Third_Party/LVGL/lvgl/src`

The project configuration:

- Defines `LV_CONF_INCLUDE_SIMPLE`.
- Includes the LVGL source directory in the compiler include paths.
- Excludes non-source directories such as `demos`, `examples`, `tests` and `docs` from the build.
- Stores the LVGL configuration in `Core/Inc/lv_conf.h`.

## Expected Output

### Debug UART

Connect to the ST-LINK virtual COM port using **115200 baud, 8N1**.

```text
--- RVA35HI-NUC144A + NUCLEO-F767ZI demo ---
Flash JEDEC ID   : EF 40 17
LittleFS         : mounted, boot count 1
LittleFS usage   : 3 of 2048 blocks
LCD ID (RDDID)   : 14 80 26
LCD resolution   : 480 x 320
Touch ILI2130    : found at 0x41
Ready: use the touch screen, open the USB COM port to test echo.
```

The boot counter increases by one after every reset, demonstrating data persistence in external flash.

### USB CDC Virtual COM Port

The USB CDC interface echoes received data. The baud rate selected by the terminal application is ignored by the USB CDC interface.

```text
> Hello World
ECHO: Hello World
```

## Device Information

The following values are read directly from the hardware during initialization.

### External Flash – JEDEC ID (Command 0x9F)

| Byte | Value | Meaning |
|------|-------|---------|
| 0 | 0xEF | Manufacturer: Winbond |
| 1 | 0x40 | Memory type: W25Q64JV-IQ/JQ |
| 2 | 0x17 | Capacity: 2^23 bytes = 64 Mbit |

`W25Q_Init()` checks the manufacturer and capacity bytes before continuing. This allows a missing or incompatible flash device to be detected instead of silently returning invalid data such as `0xFF`.

### LCD Controller ID – RDDID (Command 0x04)

| Byte | Value | Meaning |
|------|-------|---------|
| 1 | 0x14 | ID1, module manufacturer |
| 2 | 0x80 | ID2, module/driver version |
| 3 | 0x26 | ID3, module/driver identifier |

Byte 0 of the RDDID response is a dummy read and is discarded by the driver.

The controller ID is read through the same FMC interface used for display operations. A valid response also confirms that the LCD read path (RD, D0–D7) is working correctly.

### Touch Controller – ILI2130 (24-byte Report)

The ILI2130 controller pulls its INT line low when a new touch report is available. The firmware then reads 24 bytes from I2C address `0x41`.

Only the first contact is decoded in this demo.

| Byte | Content |
|------|---------|
| 0 | Report ID, always `0x48` |
| 1 | Contact flags, bit 6 (`0x40`) set while touched |
| 2–3 | X coordinate, little-endian (0–479) |
| 4–5 | Y coordinate, little-endian (0–319) |
| 6–23 | Not used by this demo |

On release, the controller sends another report with bit 6 of byte 1 cleared while repeating the last coordinates. Therefore, the contact flag rather than the coordinate values is used to determine whether the panel is being touched.

With the LCD configured in landscape orientation (ILI9488 orientation 1), the touch axes match the screen axes, so the X and Y coordinates are used directly without additional transformation.

Example of a touch press printed on the debug UART:

```text
Touch x=366 y=149  raw x=366 y=149  id=48 flags=40
  report: 48 40 6E 01 95 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
Touch released
  report: 48 00 6E 01 95 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
```

Here:

- X = `0x016E` = 366
- Y = `0x0095` = 149

These coordinates correspond to the position of the **Change Colour** button on the demo screen.

## External Flash and Filesystem

The W25Q64JV external NOR flash is accessed through the STM32 QUADSPI peripheral in indirect mode. LittleFS is used as the filesystem for persistent data storage.

| Parameter | Value |
|-----------|-------|
| Flash capacity | 64 Mbit (8 MB) |
| Block size | 4096 bytes (one erase sector) |
| Block count | 2048 |
| Program size | 256 bytes (one page) |
| Read size | 16 bytes |
| Access mode | QUADSPI indirect (no memory-mapped reads) |

The flash driver uses:

- **Read:** Fast Read Quad I/O (`0xEB`).
- **Write:** Quad Input Page Program (`0x32`).
- **Erase:** 4 KB sector erase.

## LVGL Port

The project integrates LVGL 9.5 with a custom display and touch input port.

| Item | Setting |
|------|---------|
| Version | 9.5.0 |
| Colour format | RGB565 |
| Render mode | Partial, one buffer of 480 × 40 pixels (38.4 KB) |
| Flush callback | `ili9488_DrawRGBImage()` over FMC |
| Input device | ILI2130, read only after its INT line fires |
| Tick source | `HAL_GetTick()` |
| Memory allocation | C library `malloc` (thread-safe newlib locks) |
| OS | LVGL runs in the default FreeRTOS task only |

## Project Layout

```text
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

- **FMC timing:** The FMC timings configured in the `.ioc` file are conservative, so full-screen redraws are visibly slow. They can be optimized once the panel timing requirements have been characterized.
- **Linker warning:** STM32CubeIDE 2.x (GCC 14) may print a linker warning related to `crtn.o` and an executable stack. This originates from the toolchain startup files and has no effect on a Cortex-M target. Adding `-Wl,--no-warn-execstack` to the linker flags suppresses the warning.
- **Memory allocation and USB:** `malloc` is used by the USB stack from interrupt context. The project uses CubeMX thread-safe newlib locking (strategy 4) to handle memory allocation with FreeRTOS.

## Third-Party Code and Licenses

| Component | Files | Source | License |
|-----------|-------|--------|---------|
| ILI9488 driver | `ili9488.c/.h`, `lcd.h` | [lib_ili9488](https://github.com/HinsTech-GmbH/lib_ili9488) by HinsTech GmbH (melektron), based on ST BSP drivers and IO drivers from [stm32_graphics_display_drivers](https://github.com/RobertoBenjami/stm32_graphics_display_drivers) by Roberto Benjami | See original repositories |
| W25Q QSPI driver | `w25q_mem.c/.h`, `libs.h` | [STM32-W25Q-QSPI](https://github.com/Crazy-Geeks/STM32-W25Q-QSPI) by Dmitriy Semenov (Crazy_Geeks) | MIT |
| LVGL | `Middlewares/Third_Party/LVGL/lvgl` | [lvgl/lvgl](https://github.com/lvgl/lvgl) v9.5.0 | MIT |
| LittleFS | `lfs.c/.h`, `lfs_util.c/.h` | [littlefs-project/littlefs](https://github.com/littlefs-project/littlefs) | BSD-3-Clause |
| HAL, CMSIS, USB Device library, FreeRTOS | `Drivers/`, `Middlewares/` | STM32CubeF7 by STMicroelectronics | As provided in each folder |

### W25Q Driver Modifications

The original W25Q driver was adapted for this board with the following changes:

- `W25Q_Init()` reads and verifies the JEDEC ID instead of relying on the device ID.
- The internal status register copy is updated on every status read, ensuring that the QE bit is written only when it is actually cleared.
- Fast Read Quad I/O (`0xEB`) sends the mode byte (`0xFF`) followed by four dummy cycles, as required by the W25Q64JV.
- `W25Q_ReadJEDECID()` was implemented to provide direct access to the flash JEDEC identification.
