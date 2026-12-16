# Trace

## what is Trace
Trace is a 8 channel logic analyzer connect it to anything from an arduino ,esp,stm,flight controllers which is basically like a pocket oscilloscope using rp 2040

## Back story
While working on one of my project,I realized how useful it would be to have one of thee cause alot of fuck up takes place either via a nreadboard or a fucked up pin or smtg else cause this exactly happened to me once and wanted to build one on my own and started making it.

## Features
- RP2040 microcontroller
- 8 digital input channels
- Up to 100MS/s target sampling rate
- 3.3v and 5v logic compatibility
- USB-C power and data connectivity
- 2MB external QSPI flash
- ESD protection
- PIO and DMA-based signal capture
- BOOTSEL and RESET buttons
- Planned pulseView compatibility

## Instructions
- Install all the dependencies
- flash the chip while holding the bootsel and kaboom
- connect the gnd pins to the gnd of the circuit and the signal to one of the signal channel pin
- open serial monitor and you can see all the reading
- to capture send c to capture the readings

  
## Schematics
![S1](PHOTOS/S1.png)


## PCB
![P1](PHOTOS/P1.png)

[P2](PHOTOS/P2.png)

![P3](PHOTOS/P3.png)

![P4](PHOTOS/P4.png)

## BOM

| Item | Service | Link | Price |
|---|---|---|---:|
| TRACE RP2040 Logic Analyzer | PCB and PCBA | [JLCPCB](https://jlcpcb.com) | 104.47 |

