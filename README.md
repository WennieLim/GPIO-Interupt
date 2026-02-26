# GPIO-Interupt
# STM32 Voting Counter System (Interrupt-Based)

## Project Overview

This project implements a two-candidate voting counter system using the STM32F4 microcontroller.

Each candidate has:
- A dedicated push button
- A 7-segment display showing vote count (0–9)

The system uses External Interrupts (EXTI) instead of polling for better efficiency and responsiveness.

---

## Features

- Candidate A vote counter (PA4)
- Candidate B vote counter (PA1)
- Reset button (PA0)
- Interrupt-based button detection
- Rising-edge trigger detection
- Separate 7-segment displays
- Common cathode 7-segment support
- Maximum count limited to 9 votes

---

## Hardware Requirements

- STM32F4 Discovery Board (or STM32F4 series MCU)
- 2 × Common Cathode 7-Segment Displays
- 3 × Push Buttons
- Current limiting resistors
- Breadboard and jumper wires

---

## Pin Configuration

| Function     | GPIO Pin | Description                     |
|--------------|----------|---------------------------------|
| Reset        | PA0      | Reset both counters             |
| Candidate B  | PA1      | Increment Candidate B           |
| Candidate A  | PA4      | Increment Candidate A           |
| 7-Segment A  | GPIOB    | Output display for Candidate A  |
| 7-Segment B  | GPIOC    | Output display for Candidate B  |

---

## Software Architecture

### GPIO Configuration

- GPIOA → Input with pull-down resistors
- GPIOB → Output (7-segment A)
- GPIOC → Output (7-segment B)

### Interrupt Configuration

External interrupts enabled for:
- EXTI0 → PA0
- EXTI1 → PA1
- EXTI4 → PA4

Trigger type:
- Rising edge detection

### Interrupt Handlers

| Interrupt          | Purpose                |
|--------------------|------------------------|
| EXTI0_IRQHandler   | Reset flag             |
| EXTI1_IRQHandler   | Candidate B flag       |
| EXTI4_IRQHandler   | Candidate A flag       |

The main loop checks these flags and updates the display accordingly.

---

## System Operation

1. Button press triggers an EXTI interrupt.
2. Corresponding flag variable is set.
3. Main loop detects the flag.
4. Vote counter increments (maximum 9).
5. Display updates.
6. Reset button clears both counters.

---

## 7-Segment Lookup Table (Common Cathode)

```c
uint8_t Display[] = {
0x3F, //0
0x06, //1
0x5B, //2
0x4F, //3
0x66, //4
0x6D, //5
0x7D, //6
0x07, //7
0x7F, //8
0x6F  //9
};
