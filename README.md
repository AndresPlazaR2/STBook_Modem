# Atari STBook WiFi Modem

I have a fascination with Atari computers (whatever 8 or 16 bits), and I would have loved to work at Atari (Corp. or Inc.).
Of course that's not possible, so the next best thing is to create some hardware and software for these beloved computers.

![Two Atari STBook side by side.](/images/two_stbook.jpg)

I'm fortunate to own two(!) Atari STBook computers, that I have been able to repair (see [Exxos Forum](https://www.exxosforum.co.uk/forum/viewtopic.php?t=7118)) and are fully functional. Obviously, the next step was to make some hardware for them. :-)

To make it more functional, I thought a WiFi modem was a good idea. The STBook was designed with space to install an internal modem (under the Vector pad), but none was designed or sold. So, I went and designed an internal WiFi modem for the Atari STBook.

![Internal WiFi modem](/images/modem2.jpg)

I will describe the three components of the modem, but this is not a chronological description on how the decisions where made; all three were influenced by each other.

## Hardware

The usable space to hold the modem is 50 mm (width) by 65 mm (length) by 9.4 mm (height). Because of this, I choose an ESP32 C3 Supermini development board [Amazon link to the one I bought](https://www.amazon.com/dp/B0F12GFHXM?th=1) that would provide the modem functionality; it has only 4 mm height.

![Space for the internal modem, under the Vector pad](/images/modem_space_small.jpg)

The internal modem connector of the STBook provides 11 lines (see page 3 of the [schematics](/docs/STBook_Schematic_3-18-1992.pdf)):

1. VCC (5V)
2. /CD
3. /RX
4. /TX
5. /DTR
6. /RTS
7. /CTS
8. /RI
9. /Modem On
10. Modem Wake
11. Ground

The _Modem On_ signal is also connected to the internal [MAX241 chipset](/docs/MAX241E.pdf) (this chip provides the signal translation for the RS232 port in the back): when the line is low, the MAX241 is enabled. Pin 9 is the inverted signal, so it is high when the MAX241 is enabled. This is perfect, because I wanted to be able to turn on
and off the internal modem, so it does not use battery when it is not in use.

The _Modem Wake_ signal is used to wake the STBook if there is modem activity; I decided not to bother with that.

The other lines are regular RS232 signals.



## Firmware

## Software

## Installation

## Using it
