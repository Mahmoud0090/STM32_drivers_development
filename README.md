# STM32F446xx Peripheral Drivers

Bare-metal peripheral drivers for the STM32F446RE (Cortex-M4), written directly against hardware registers — no HAL, no LL library.

## Drivers

| Driver | Peripherals | Features |
|---|---|---|
| GPIO | GPIOA–GPIOH | Input/Output/AF/Analog, push-pull/open-drain, EXTI interrupts |
| SPI | SPI1–SPI4 | Master/Slave, full/half-duplex, 8/16-bit, polling + interrupts |
| I2C | I2C1–I2C3 | Master/Slave, standard & fast mode, polling + interrupts |
| USART | USART1–3/6, UART4–5 | Configurable baud/parity/stop bits, HW flow control |
| RCC | — | PCLK1/PCLK2 frequency helpers for baud-rate calculations |

