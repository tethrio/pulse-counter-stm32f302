# Pulse counter controller on the STM32F302

Firmware for a two-channel length and pulse counter used on industrial lines, written in 2019 and
2020 and run on the production hardware. A quadrature encoder on the line feeds a hardware timer.
The controller shows the count and the line speed on a 6-digit seven-segment display, fires two
trigger outputs at set positions, and drives two block outputs through up to five block and unblock
windows per channel. Settings are entered with four keys and kept in internal flash.

This is the original project with light changes for publication, listed below. It has not been run
on hardware since those changes.

## What it does

TIM2 runs in encoder mode on the A and B inputs, so direction is handled in hardware. Counts can be
shown in pulses, millimetres, metres or inches, converted from the wheel circumference.

For line speed, TIM17 interrupts at a fixed rate and the firmware takes the count change since the
last interrupt, including any counter rollover.

TIM2 output-compare channels match the set count for each channel and start a one-pulse timer, so
each trigger output gives a pulse of set width at the set position. Each channel also has five
block and unblock positions, and its block output is on between a block position and the matching
unblock position.

In the second operating mode, the cutter input restarts both trigger timers on each cut instead of
counting to a set value.

The display is a multiplexed 6-digit seven-segment unit with a decimal point for the metre view.
The settings menu uses the shift, return, enter and increment keys.

## Hardware

STM32F302CBT6 (Cortex-M4F, 128 KB flash, 32 KB RAM).

| Function | Pins |
|---|---|
| Encoder A and B (TIM2 encoder mode) | PA0, PA1 |
| Cutter input | PA4 |
| Trigger outputs 1 and 2 | PA8, PA6 |
| Block outputs 1 and 2 | PA2, PA3 |
| Keys: shift, return, enter, increment | PC14, PC15, PA5, PA7 |
| Seven-segment digit select | PB10, PB11, PB0, PB1 |

`PulseCounterController.ioc` is the STM32CubeMX configuration with the full pin and timer setup.

## Build

```console
sudo apt install gcc-arm-none-eabi
make          # build/pulse-counter.elf, .bin and .hex
make flash    # needs st-flash and an ST-LINK
```

The firmware builds with no compiler warnings. CI builds it on every change.

## Changes for publication

- Build files from the original IDE, compiled binaries, an older copy of the sources and a
  spreadsheet of the pin plan were left out; the pin table above replaces the spreadsheet.
- A Makefile was added. It builds with `-fcommon`, as the 2019 compiler did by default.

## Licence

The application code (`Src/main.c` user sections, `Src/SevenSegment.c`, `Inc/SevenSegment.h`) is
MIT, see `LICENSE`. The STM32 HAL, CMSIS and CubeMX-generated parts keep the STMicroelectronics and
Arm licences in their file headers.

Follow Tethrio on [LinkedIn](https://www.linkedin.com/company/145337401/).
