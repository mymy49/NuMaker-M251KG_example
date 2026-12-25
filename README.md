# NuMaker-M251KG_example

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://github.com/mymy49/NuMaker-M251KG_example/blob/master/LICENSE)
[![API Docs](https://img.shields.io/badge/Docs-Doxygen-blue.svg)](https://mymy49.github.io/NuMaker-M251KG_example/)
![Board](https://img.shields.io/badge/Board-NuMaker--M251KG-orange.svg)
[![RTOS](https://img.shields.io/badge/RTOS-yss%20OS%20%2B%20yss--nuvoton-informational.svg)](https://mymy49.github.io/yss-nuvoton/)

Example firmware repository for the **Nuvoton NuMaker-M251KG** (ARM Cortex-M23) development board, created as part of the **yss OS** personal hobby project using the **yss-nuvoton** target port package and companion peripheral/filesystem modules.

---

## Key Features & Included Sample Projects

All examples pull in [yss-nuvoton](https://github.com/mymy49/yss-nuvoton) (with the nested [yss](https://github.com/mymy49/yss) RTOS core), [yss-filesystem](https://github.com/mymy49/yss-filesystem), and board/device drivers under `module/` as Git submodules, keeping application code cleanly separated from kernel and driver implementations.

| Sample Project (`SampleCode/`) | Demonstrated Features |
|---|---|
| **`runtime/`** | `initializeYss()` kernel bring-up, hardware timer binding (`YSS_RUNTIME_TIMER`, `YSS_DELAY_TIMER`), and monotonic millisecond uptime output via `runtime::getMsec()` and `debug_printf()`. |
| **`LED_blink/`** | Periodic 1 Hz on-board red LED blinking using `thread::delay(500)` and the shared `Led` helper (`common/dev/led.h`). |
| **`UART/`** | Interrupt-buffered `uart0` ring-buffer echo (115200 8N1 over Nu-Link2-Me VCOM) combined with a non-blocking 20 ms activity LED pulse via a one-shot `trigger` (`trigger::add`, `trigger::run`). |
| **`CRC/`** | Hardware CRC-32 calculation over 32-bit word data (`crc.calculate()`, polynomial `0x04C11DB7`, seed `0xFFFFFFFF`). |
| **`EADC/`** | Continuous dual-channel 14-bit Enhanced ADC acquisition (`PB0`, `PB1`) with Level-14 low-pass filtering (`Adc::LPF_LV14`, `Adc::RES_BIT14`). |
| **`MutexWatchdog/`** | Deadlock and prolonged lock-contention detection using `THREAD_WATCHDOG_ENABLE`, `THREAD_WATCHDOG_OVERFLOW_TIME` (1000 ms), and a custom `mutexWatchdogHandler()` override. |
| **`2.8inch TFT Touch Shield Rev2.1/`** | Multi-page interactive GUI demo (splash logo, main menu, 2-point touch calibration saved to internal Flash page 511 with hardware CRC-32 integrity check via `common/memory.h`, and drawing app) combining ST7789V TFT LCD (`TurtleShip` `FrameBufferRgb565LE`), `XPT2046` touch + `TouchEventDispatcher`, `TaskManager` page transitions, and SPI SD card + FAT32 (`yss-filesystem`). |

### Shared Board Utilities & Submodules
- **`common/`**:
  - `common/dev/led.h` / `dev_led.cpp`: Active-low control helper (`Led::initialize()`, `Led::red()`) for the NuMaker-M251KG red user LED (`PB14`).
  - `common/memory.h` / `memory.cpp`: Persistent configuration storage (`memory_t`) on internal APROM Flash page 511 validated with hardware CRC-32.
- **Git Submodules**:
  - `yss-nuvoton/` (with nested `yss/`): Nuvoton NuMicro peripheral drivers, MSP clock setup, peripheral instances, and yss OS core.
  - `yss-filesystem/`: FAT32 filesystem (`Fat32`, `File`, `Directory`) and SPI SD card mass-storage driver (`SpiSdCard`).
  - `module/2.8inch_TFT_Touch_Shield_Rev2.1/` (with nested `ST7789V/` and `TurtleShip/`): Waveshare 2.8-inch TFT LCD shield driver and 2D graphics library.
  - `module/XPT2046/`: 4-wire resistive touch screen controller driver.
  - `module/Lpf/`: Time-aware first-order low-pass filter class.
  - `module/ValueDisplay/`: Numeric value rendering helper for TurtleShip LCD UIs.

---

## Repository Structure

```text
NuMaker-M251KG_example/
├── SampleCode/
│   ├── runtime/                           # Monotonic uptime counter example
│   ├── LED_blink/                         # Non-blocking thread::delay() LED blink example
│   ├── UART/                              # Interrupt-buffered UART0 echo + one-shot trigger LED
│   ├── CRC/                               # Hardware CRC-32 accelerator example
│   ├── EADC/                              # Dual-channel 14-bit EADC acquisition example
│   ├── MutexWatchdog/                     # Mutex deadlock watchdog detection example
│   └── 2.8inch TFT Touch Shield Rev2.1/   # TFT LCD, XPT2046 touch, Flash config & FAT32 SD demo
├── common/
│   ├── dev/                               # On-board LED driver helper (led.h, dev_led.cpp)
│   ├── memory.h                           # Flash-backed calibration/config storage interface
│   └── memory.cpp                         # Internal Flash page 511 + CRC-32 persistence
├── module/
│   ├── 2.8inch_TFT_Touch_Shield_Rev2.1/   # Submodule: Waveshare 2.8" TFT shield (ST7789V + TurtleShip)
│   ├── XPT2046/                           # Submodule: Resistive touch controller driver
│   ├── Lpf/                               # Submodule: Low-pass filter utility
│   └── ValueDisplay/                      # Submodule: Numeric LCD display helper
├── yss-filesystem/                        # Submodule: FAT32 filesystem & SPI SD card driver
└── yss-nuvoton/                           # Submodule: Nuvoton drivers, MSP, instances & yss OS core
```

---

## Development Environment & Hardware Specifications

- **Target Board**: Nuvoton **NuMaker-M251KG**
- **Target MCU**: **M251KG6AE** (ARM Cortex-M23, ARMv8-M Baseline, soft-float ABI)
- **IDE & Toolchain**:
  - [Rowley CrossWorks for ARM](https://www.rowley.co.uk/arm/index.htm) (C++11 / `gnu++11`, `M251` target support package)
  - ARM GNU Toolchain (`arm-none-eabi-g++`)
- **Dependencies**:
  - `yss-nuvoton` (including `yss`), `yss-filesystem`, and `module/*` Git submodules
  - Nuvoton M251 CMSIS Device & StdDriver headers (supplied by the CrossWorks M251 target package or Nuvoton M251 BSP)
- **Debug / Flash Interface**: On-board Nu-Link2-Me (SWD / ADIv5)

### Hardware Pin Map (Used Across Samples)

| Function | MCU Pin | Notes | Used In |
|---|---|---|---|
| User Red LED | `PB14` | Push-pull output, active-low (`LOW` = ON) | `LED_blink`, `UART`, `MutexWatchdog` |
| UART0 RXD / TXD | `PB12` / `PB13` | 115200 8N1 (Nu-Link2-Me Virtual COM Port) | `UART` |
| EADC0 CH0 / CH1 | `PB0` / `PB1` | 14-bit analog input with LPF Level-14 | `EADC` |
| SPI0 MOSI / MISO / CLK | `PA0` / `PA1` / `PA2` | Shared SPI0 master bus (LCD, Touch, SD Card) | `2.8inch TFT Touch Shield Rev2.1` |
| TFT LCD CS / BL / DC | `PA3` / `PA4` / `PA6` | ST7789V chip select, backlight, data/command | `2.8inch TFT Touch Shield Rev2.1` |
| Touch CS / PENIRQ | `PC3` / `PC5` | XPT2046 chip select and touch interrupt pin | `2.8inch TFT Touch Shield Rev2.1` |
| SD Card CS | `PC2` | SPI SD card chip select (3.3 V) | `2.8inch TFT Touch Shield Rev2.1` |

---

## Installation & Build

### 1. Clone Recursively
Clone the repository together with `yss-nuvoton`, `yss`, `yss-filesystem`, and all `module/*` submodules:

```bash
git clone --recursive https://github.com/mymy49/NuMaker-M251KG_example.git
```

If already cloned without `--recursive`, initialize and update all nested submodules:

```bash
git submodule update --init --recursive
```

### 2. Build & Flash (Rowley CrossWorks for ARM)
1. Open the desired sample project file, e.g. `SampleCode/runtime/Example.hzp` or `SampleCode/UART/Example.hzp`, in Rowley CrossWorks for ARM.
2. Select the `THUMB Debug` or `THUMB Release` build configuration.
3. Connect the NuMaker-M251KG board via USB (Nu-Link2-Me SWD).
4. Build the solution (`F7`) and download/debug (`F5`) using the `M251_AP_256_Loader.elf` flash loader.
5. Open the CrossWorks Debug Terminal (for `runtime`, `CRC`, `EADC`) or a 115200 8N1 serial terminal on the Nu-Link2-Me VCOM port (for `UART`).

---

## Quick Start Examples

### 1. Minimal Runtime Tracking (`SampleCode/runtime/app/src/main.cpp`)
```cpp
#include <yss.h>
#include <bsp.h>
#include <yss/debug.h>
#include <util/runtime.h>

int main(void)
{
    // 1. Initialize operating system kernel and runtime/delay timers
    initializeYss();

    // 2. Initialize board-specific hardware
    initializeBoard();

    thread::delay(1000);

    // 3. Continuously print elapsed system uptime in milliseconds
    while (1)
    {
        debug_printf("%d\r", (uint32_t)runtime::getMsec());
    }
}
```

### 2. Interrupt-Buffered UART Echo & One-Shot Trigger (`SampleCode/UART/app/src/main.cpp`)
```cpp
#include <yss.h>
#include <bsp.h>

void trigger_blinkLed(void)
{
    Led::red(true);
    thread::delay(20);
    Led::red(false);
}

int main(void)
{
    initializeYss();
    initializeBoard();

    // Register a one-shot trigger for non-blocking 20 ms LED activity blinks
    triggerId_t id = trigger::add(trigger_blinkLed, 512);

    while (1)
    {
        uint32_t count = uart0.getRxCount();
        if (count > 0)
        {
            trigger::run(id);
            int8_t *buf = uart0.getRxBuffer();
            uart0.transmit(buf, count);
            uart0.releaseRxBuffer(count);
        }
        else
        {
            thread::yield();
        }
    }
}
```

### Key `config.h` Settings
```cpp
#define YSS_RUNTIME_TIMER   RUNTIME_TIMER0  // Hardware timer for runtime::getMsec()/getUsec()
#define YSS_DELAY_TIMER     RUNTIME_TIMER1  // Hardware timer for thread::delay()/delayUs()
#define THREAD_GIVEN_CLOCK  20000           // SysTick cycles per thread time slice
#define MAX_THREAD          16              // Maximum concurrent threads/triggers
```

---

## Documentation & References

- **Project Doxygen API Reference**: [https://mymy49.github.io/NuMaker-M251KG_example/](https://mymy49.github.io/NuMaker-M251KG_example/)
- **yss-nuvoton API Reference**: [https://mymy49.github.io/yss-nuvoton/](https://mymy49.github.io/yss-nuvoton/)
- **yss OS Core API Reference**: [https://mymy49.github.io/yss/](https://mymy49.github.io/yss/)
- **yss-filesystem Repository**: [https://github.com/mymy49/yss-filesystem](https://github.com/mymy49/yss-filesystem)
- **2.8inch TFT Touch Shield Rev2.1 Docs**: [https://mymy49.github.io/2.8inch_TFT_Touch_Shield_Rev2.1/](https://mymy49.github.io/2.8inch_TFT_Touch_Shield_Rev2.1/)
- **XPT2046 Touch Driver Docs**: [https://mymy49.github.io/XPT2046/](https://mymy49.github.io/XPT2046/)
- **yss OS Wiki**: [https://github.com/mymy49/yss/wiki](https://github.com/mymy49/yss/wiki)

---

## License & Author

- **Note**: This example repository is maintained as part of the yss OS personal hobby project and is provided "as is" under the terms of the MIT License.
- **License**: Released under the [MIT License](https://github.com/mymy49/NuMaker-M251KG_example/blob/master/LICENSE).
- **Author**: Yoon-Ki Hong (`@author Yoon-Ki Hong`)
