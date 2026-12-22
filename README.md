# NuMaker-M251KG_example

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![API Docs](https://img.shields.io/badge/Docs-Doxygen-blue.svg)](https://mymy49.github.io/NuMaker-M251KG_example/)
[![Board](https://img.shields.io/badge/Board-NuMaker--M251KG-orange.svg)]()
[![RTOS](https://img.shields.io/badge/RTOS-yss%20OS%20%2B%20yss--nuvoton-informational.svg)](https://mymy49.github.io/yss-nuvoton/)

Example firmware repository for the **Nuvoton NuMaker-M251KG** (ARM Cortex-M23) development board powered by **yss OS** and the **yss-nuvoton** target port package.

---

## Key Features & Sample Projects

- **Modular RTOS Integration**: Pulls in [yss-nuvoton](https://github.com/mymy49/yss-nuvoton) (and nested [yss](https://github.com/mymy49/yss) OS core) as Git submodules, keeping application code cleanly separated from kernel and MCU driver sources.
- **Included Sample (`SampleCode/runtime/`)**:
  - Demonstrates `initializeYss()` kernel startup, automatic hardware timer binding (`YSS_RUNTIME_TIMER = RUNTIME_TIMER0`, `YSS_DELAY_TIMER = RUNTIME_TIMER1`), and monotonic millisecond uptime measurement via `runtime::getMsec()` printed over the SWD debug console (`debug_printf()`).
  - Pre-configured Rowley CrossWorks for ARM project (`SampleCode/runtime/Example.hzp`) with `config.h` switches ready to enable BPWM, EADC, I2C, I2S, PWM, QSPI, SPI, TIMER, UART, USPI, and UUART peripherals.

---

## Repository Structure

```text
NuMaker-M251KG_example/
├── SampleCode/
│   └── runtime/
│       ├── Example.hzp       # Rowley CrossWorks for ARM project file (M251KG6AE)
│       └── app/
│           ├── inc/
│           │   ├── bsp.h     # Board Support Package interface
│           │   └── config.h  # Scheduler, timer, and peripheral enable switches
│           └── src/
│               ├── bsp.cpp   # Board hardware initialization hook
│               └── main.cpp  # Runtime uptime measurement example
├── module/                   # Optional external device/display modules
└── yss-nuvoton/              # Git submodule: Nuvoton drivers, MSP, instances, and yss OS core
```

---

## Development Environment & Hardware Specifications

- **Target Board**: Nuvoton **NuMaker-M251KG**
- **Target MCU**: **M251KG6AE** (ARM Cortex-M23, ARMv8-M Baseline, soft-float ABI)
- **IDE & Toolchain**:
  - [Rowley CrossWorks for ARM](https://www.rowley.co.uk/arm/index.htm) (C++11 / `gnu++11`, `M251` target support package)
  - ARM GNU Toolchain (`arm-none-eabi-g++`)
- **Dependencies**:
  - `yss-nuvoton` submodule (includes `yss` OS core submodule)
  - Nuvoton M251 CMSIS Device & StdDriver headers (supplied by CrossWorks M251 target package or Nuvoton M251 BSP)
- **Debug / Flash Interface**: On-board Nu-Link2-Me (SWD / ADIv5)

---

## Installation & Build

### 1. Clone Recursively
Clone the repository together with `yss-nuvoton` and the nested `yss` submodule:

```bash
git clone --recursive https://github.com/mymy49/NuMaker-M251KG_example.git
```

If already cloned without `--recursive`, initialize all nested submodules:

```bash
git submodule update --init --recursive
```

### 2. Build & Flash (Rowley CrossWorks for ARM)
1. Open `SampleCode/runtime/Example.hzp` in Rowley CrossWorks for ARM.
2. Select the `THUMB Debug` or `THUMB Release` build configuration.
3. Connect the NuMaker-M251KG board via USB (Nu-Link2-Me SWD).
4. Build the solution (`F7`) and download/debug (`F5`) using the `M251_AP_256_Loader.elf` flash loader.
5. Open the Debug Terminal in CrossWorks to observe the live millisecond uptime readout.

---

## Quick Start Code (`SampleCode/runtime/app/src/main.cpp`)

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

    // 3. Continuously print elapsed system uptime in milliseconds
    while (1)
    {
        debug_printf("%d\r", (uint32_t)runtime::getMsec());
    }
}
```

### Key `config.h` Settings (`SampleCode/runtime/app/inc/config.h`)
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
- **yss OS Wiki**: [https://github.com/mymy49/yss/wiki](https://github.com/mymy49/yss/wiki)

---

## License & Author

- **License**: Released under the [MIT License](LICENSE).
- **Author**: Yoon-Ki Hong (`@author Yoon-Ki Hong`)
