# STM32F401RE Nucleo Bare-Metal Drivers

A collection of embedded C drivers for the NUCLEO-F401RE board. The drivers access peripheral registers directly through C structures and bit operations, without the STM32 HAL.

The project opens in STM32CubeIDE. The default [main.c](STM32F401RE_nucleo_drivers/Src/main.c) contains an empty loop, so flashing it produces no visible output. Use the [LED example](#blink-the-user-led) below for a first hardware check.

## Peripheral drivers

| Peripheral | What the code provides |
| --- | --- |
| GPIO | Pin configuration, pin and port reads and writes, output toggling, and external interrupt handling |
| SPI | Peripheral configuration, polling and interrupt-driven transfers, and overrun flag handling |
| I2C | Master transfers, repeated starts, slave byte access, and event and error interrupt handlers |
| USART | Serial configuration, blocking transfers, and interrupt-driven communication |
| RCC | APB1 and APB2 peripheral clock calculations using clock source and prescaler settings |

**Clock limitation.** `RCC_PLLOutClk()` currently returns zero. If the PLL supplies the system clock, implement this function before relying on the calculated peripheral clocks for baud rates or bus timing.

## Build and flash

1. Install STM32CubeIDE and clone or download the repository. Extract the ZIP if you downloaded it.
2. In STM32CubeIDE, select **File → Import → General → Existing Projects into Workspace**.
3. Select the `STM32F401RE_nucleo_drivers` folder containing `.project` and `.cproject`, then click **Finish**.
4. On case-sensitive file systems, apply the two include corrections below.
5. To see the LED blink, replace the contents of `Src/main.c` with the example below.
6. Connect the board through its ST-LINK USB connector using a data cable. Select **Project → Build Project**, then **Run → Run**.

### Header names on case-sensitive systems

In [STM32_driver.h](STM32F401RE_nucleo_drivers/Driver/Inc/STM32_driver.h), change these two includes to match the filenames in `Driver/Inc`.

| Current include | Correct include |
| --- | --- |
| `"STM32_GPIO_driver.h"` | `"STM32_gpio_driver.h"` |
| `"STM32_SPI_driver.h"` | `"STM32_SPI_Driver.h"` |

## Blink the user LED

The onboard LD2 LED uses PA5 on the standard NUCLEO-F401RE board. This example enables the GPIOA clock, configures PA5 as a push-pull output, and toggles it continuously.

```c
#include "STM32_driver.h"

int main(void)
{
    GPIO_Handle led = {0};
    led.pGPIO = GPIOA;
    led.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_5;
    led.GPIO_PinConfig.GPIO_PinMode = GPIO_OUT_MODE;
    led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_LOW_SPEED;
    led.GPIO_PinConfig.GPIO_PinOTY = GPIO_OT_PP;
    led.GPIO_PinConfig.GPIO_PLPD_Control = GPIO_NOPUPD;

    GPIO_Peri_Clk_Enable(GPIOA);
    GPIO_Init(&led);

    for (;;) {
        GPIO_TogglePin(GPIOA, GPIO_PIN_NO_5);
        for (volatile uint32_t i = 0; i < 500000; ++i) {
            // Approximate delay for a visible blink.
        }
    }
}
```

The blink rate depends on the CPU clock and compiler settings. If you start a debug session and execution pauses at `main()`, press **Resume** to run the loop.

## Project structure

All paths below are relative to `STM32F401RE_nucleo_drivers/`.

| Path | Contents |
| --- | --- |
| [Driver/Inc/](STM32F401RE_nucleo_drivers/Driver/Inc/) | Register definitions, configuration structures, and public driver functions |
| [Driver/Src/](STM32F401RE_nucleo_drivers/Driver/Src/) | GPIO, SPI, I2C, USART, and RCC implementations |
| [Src/](STM32F401RE_nucleo_drivers/Src/) | Application entry point and system support files |
| [Startup/](STM32F401RE_nucleo_drivers/Startup/) | Startup assembly and interrupt vector table |
| `STM32F401RETX_FLASH.ld` and `STM32F401RETX_RAM.ld` | Linker scripts for Flash and RAM builds |
