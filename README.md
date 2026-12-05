# Embedded Dishwasher Control System

Dishwasher finite state machine on **Atmel SAM4L8** (ARM Cortex-M4), driven with interrupts. 
Built under timed exam specifications with previous coursework as reference.

## System Architecture
* **Finite State Machine (`src/main.c`):** Manages `CYCLE` selection (via polled `SW1`/`SW2` 
        with 10 ms debounce), `WASH` startup sequence, `CLOSE` door-open pause state, `RUNNING` 
        countdown, and `DONE` completion.
* **Interrupt-Driven Peripherals & NVIC Priorities:**
  * **Timer Counter (100 ms IRQ):** Drives the 0.1s resolution cycle countdown independently of
        main loop or button states.
  * **GPIO Interrupt (Light Sensor):** Detects door open/closed state asynchronously, pausing the
          cycle and toggling the breadboard LED and LCD wireless icon.
  * **EIC Interrupt (`SW0`):** Switches the LCD live between the cycle countdown and internal 
          temperature (°F) while `SW0` is pressed.
  * **I²C / TWIM (`TWIM3_IRQn`):** Reads the digital temperature sensor at 10-bit 
          resolution (50 ms updates), configured with a **higher NVIC priority than EIC** 
          to prevent I²C bus preemption conflicts.

## Hardware & Pinout
* **Microcontroller:** Atmel SAM4L8 Xplained Pro (`ATSAM4LC8C`, ARM Cortex-M4)
* **Extension Board:** Atmel IO1 Xplained Pro (`EXT2` — houses light sensor & I²C digital temperature sensor)
* **Display:** C42412A Segment LCD (on-board)
* **Inputs:** On-board `SW0` (temp toggle), Breadboard `SW1` (`EXT1_PIN_7`), Breadboard `SW2` (`EXT1_PIN_8`)
* **Output:** Breadboard LED (`EXT1_PIN_6`, 330 Ω pull-down resistor)

## State Diagram
![state_diagram.png](docs/state_diagram.png)

## My Contributions vs. Coursework Context
* **Designed & Implemented:**
  * Designed the system state diagram and wrote the entire application, interrupt handlers, and 
        NVIC priority configuration from scratch based on functional specifications (no step-by-step lab manual).
  * Reused and adapted low-level peripheral drivers (`utilities_temperature_sensor.h`, 
      `utilities_lcd.h`, `utilities_eic.h`, `utilities_tc.h`) developed in prior coursework labs.

## Known Issues
* **Display Corruption on Cycle End During Temp Read:** If the wash cycle finishes while `SW0` is held 
        down (displaying internal temperature), the LCD occasionally outputs garbled numbers instead of 
        `DONE` and requires a board reset to recover. 
  * *Likely Cause:* A shared-resource conflict on the C42412A LCD driver when the 100 ms Timer Counter 
        interrupt attempts to transition the state to `DONE` while the EIC/TWIM3 temperature-read routine is mid-update.

## Build Instructions
Build circuits as specified in Inputs and Outputs (`SW1`, `SW2`, and Breadboard LED) on a breadboard. 
Open Embedded_Lab_RTOS.atsln in Microchip Studio 7, connect the SAM4L8 Xplained Pro via EDBG USB, and build/flash.