# AVR LM35 Temperature Monitor

An AVR-based digital thermometer that reads temperature from an **LM35 analog temperature sensor** using the microcontroller's built-in ADC and displays the result on a **16×2 character LCD**.

The firmware is written in Embedded C for AVR using **Microchip Studio / avr-gcc**.

## Project Overview

The LM35 produces an analog output voltage proportional to the measured temperature. The AVR's ADC converts this voltage into a 10-bit digital value. The firmware then calculates the temperature in degrees Celsius and updates the LCD.

### How It Works

1. Initialize the LCD.
2. Configure the ADC with AVCC as its voltage reference.
3. Read analog channel ADC0.
4. Convert the ADC result into temperature.
5. Display the temperature on the LCD.
6. Repeat the measurement periodically.

## Hardware

- AVR microcontroller (project configured for a 1 MHz CPU clock)
- LM35 temperature sensor
- 16×2 HD44780-compatible LCD
- 5 V regulated supply
- Jumper wires and connecting hardware

## Pin Connections

### LM35 to AVR

| LM35 pin | Connection |
|---|---|
| Vs | +5 V |
| Vout | ADC0 input |
| GND | GND |

Check the pinout of your specific LM35 package before wiring it.

### LCD to AVR

The LCD is configured for 4-bit mode. The pin mapping defined in `lcd.h` is:

| LCD signal | AVR pin |
|---|---|
| RS | PB0 |
| E | PB1 |
| D4 | PB4 |
| D5 | PB5 |
| D6 | PB6 |
| D7 | PB7 |

Connect LCD power and contrast pins according to the LCD module datasheet. Ensure the LCD and microcontroller share a common ground.

## Temperature Calculation

The LM35 has a nominal scale factor of **10 mV/°C**. With AVCC used as the ADC reference, the firmware calculates temperature using:

```text
Temperature (°C) = ADC_Value × 500 / 1024
```

This formula assumes a 5 V ADC reference and a 10-bit ADC result (0–1023).

## Software Configuration

- IDE: Microchip Studio
- Compiler: AVR-GCC
- Language: Embedded C
- CPU clock: 1 MHz (`F_CPU = 1000000UL`)
- ADC reference: AVCC
- ADC input: ADC0
- ADC prescaler: 8
- LCD interface: 4-bit mode

Make sure the actual clock configuration and ADC reference voltage match these settings. The temperature calculation will be inaccurate if the reference voltage differs from the assumed 5 V.

## Project Files

| File | Description |
|---|---|
| `main.c` | ADC initialization, sensor reading, temperature calculation, and main application loop |
| `lcd.h` | LCD pin definitions and function declarations |

The LCD function implementations must also be included in the project during compilation.

## Build and Run

1. Open the project in Microchip Studio.
2. Select the AVR device used by your hardware.
3. Set the project clock to match the actual MCU clock (1 MHz for the current firmware configuration).
4. Add the LCD driver implementation to the project.
5. Build the firmware and program the microcontroller.
6. Connect the LM35 output to ADC0 and the LCD using the pin mapping above.
7. Power the circuit and check the displayed temperature.

## Learning Objectives

This project demonstrates:

- Analog sensor interfacing
- AVR 10-bit ADC configuration and conversion
- ADC reference voltage and prescaler selection
- Converting ADC readings into physical units
- 4-bit LCD interfacing
- Displaying measured data in an embedded application

## License

No license has been specified for this project yet.
