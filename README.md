# Microwave Oven Project

An embedded firmware project that implements a microwave oven controller on a
**PIC16F877A** microcontroller (MPLAB X / XC8), using a 16x4 character LCD, a
3x4 matrix keypad, an I2C bus, and Timer0-based timekeeping.

## Project Structure

```
Microwave_Oven.X/          MPLAB X project (build with MPLAB X IDE or `make`)
├── main.c / main.h        
├── oven_dashboard.c/.h   
├── clcd.c / clcd.h       
├── matrix_keypad.c/.h    
├── i2c.c / i2c.h          
├── timers.c / timers.h    
├── nbproject/             
└── dist/, build/, out/   
```

## Hardware

| Peripheral      | Interface / Pins                                   |
|------------------|-----------------------------------------------------|
| MCU              | PIC16F877A @ 20 MHz                                 |
| Character LCD    | 4-bit mode via `PORTD` (data), `RE1` (EN), `RE2` (RS), 4 lines |
| Matrix keypad    | Rows on `RD0-RD3`, columns on `RB0-RB2`             |
| I2C bus          | Master mode, 100 kHz (e.g. for an RTC/EEPROM)       |
| Fan (output)     | `RC2`                                               |
| Buzzer (output)  | `RC1`                                               |

## Firmware Behavior

`main()` runs an infinite loop that polls the keypad and dispatches to one of
five states tracked by the global `operation` variable:

| `operation` | State               | Handler               |
|-------------|---------------------|------------------------|
| 0           | Main dashboard/menu | `dashboard()`          |
| 1           | Set cook time        | `set_micro_time()`     |
| 2           | Running/operations   | `operations_menu()`    |
| 3           | Set temperature       | `set_temp()`           |
| 4           | Pre-heating wait      | `pre_heating()`        |

### Flow
1. **Power-on splash** — `display_powerON()` shows a startup animation, then
   clears the screen.
2. **Dashboard** — main menu with 4 options: Micro, Grill, Convection, and a
   Quick Start (30-second default run).
   - Micro/Grill modes go to time entry (`operation = 1`).
   - Convection mode goes to temperature entry (`operation = 3`).
   - Quick Start jumps straight into the run state (`operation = 2`).
3. **Set time** (`set_micro_time`) — keypad digits enter `MM:SS` (seconds
   first, then minutes), with blinking digit feedback on the LCD. `*` clears
   the entry, `#` confirms and starts the cook timer.
4. **Operations menu** (`operations_menu`) — shows the countdown and lets the
   user Start/Resume, Pause, or Stop. While running, the fan is switched on
   and `total_seconds` decrements once per real second (driven by the
   Timer0-based `sec` tick). Reaching zero triggers `time_up()`.
5. **Time up** (`time_up`) — sounds the buzzer, displays "TIME UP!!! Enjoy
   your Meal", turns off the fan, and returns to the dashboard.
6. **Set temperature** (`set_temp`, Convection mode) — 3-digit temperature
   entry (°C), capped at 180°C, then proceeds to pre-heating.
7. **Pre-heating** (`pre_heating`) — a 60-second countdown wait state before
   handing control to the time-entry screen for the actual cook.

### Timing
Timer0 (`init_timer0`) generates the periodic tick that increments the global
`sec` counter, which all countdowns (`total_seconds`, `actual_preheat_sec`)
and digit-blink effects are synchronized against.

## Building

Open `Microwave_Oven.X` in **MPLAB X IDE** with the **XC8** compiler
installed, or build from the command line:

```sh
cd Microwave_Oven.X
make
```

The compiled output is produced under `dist/default/production/`.
