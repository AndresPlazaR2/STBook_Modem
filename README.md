# Atari STBook WiFi Modem

I have a fascination with Atari computers (whatever 8 or 16 bits), and I would have loved to work at Atari (Corp. or Inc.).
Of course that's not possible, so the next best thing is to create some hardware and software for these beloved computers.

![Two Atari STBook side by side.](/images/two_stbook.jpg)

I'm fortunate to own two(!) Atari STBook computers, that I have been able to repair (see [Exxos Forum](https://www.exxosforum.co.uk/forum/viewtopic.php?t=7118))
and are fully functional. Obviously, the next step was to make some hardware for them. :-)

To make it more functional, I thought a WiFi modem was a good idea. The STBook was designed with space to install an internal modem (under the Vector pad),
but none was designed or sold. So, I went and designed an internal WiFi modem for the Atari STBook.

![Internal WiFi modem](/images/modem2.jpg)

I will describe the three components of the modem, but this is not a chronological description on how the decisions where made; all three were influenced by each other.

## Hardware

The usable space to hold the modem is 50 mm (width) by 65 mm (length) by 9.4 mm (height). Because of this, I choose an ESP32 C3 Supermini Development Board
that would provide the modem functionality; it is only 4 mm in height.

![Space for the internal modem, under the Vector pad](/images/modem_space.jpg)

The internal modem connector of the STBook (brown connector of the picture above) provides 11 lines (see page 3 of the [schematics](/docs/STBook_Schematic_3-18-1992.pdf)):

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

The _Modem On_ signal is connected to the internal [MAX241 chipset](/docs/MAX241E.pdf) (this chip provides the signal translation for the RS232 port in the back): when
the line is low, the MAX241 is enabled. Pin 9 is the inverted signal, so it is high when the MAX241 is enabled. This is perfect, because I wanted to be able to turn on
and off the internal modem, so it does not use battery when it is not in use.

The _Modem Wake_ signal is used to wake the STBook if there is modem activity; I decided not to bother with that.

The other lines are regular RS232 signals.

My first attempt was to connect just power, TX and RX lines to the ESP32-C3 on a breadboard:

![Connections test of ESP32-C3](/images/modem1.jpg)

That worked perfectly fine, so the next step was to have the circuit that turns on and off the modem: for this I used an
[IRLML6402 P-Channel MOSFET](/docs/infineon-irlml6402-datasheet-en.pdf) with the drain connected to a Zener diode (and this connected to the 5V pin of the ESP32),
the gate connected to a 100 Ohms resistor (and this connected to the _/Modem On_ signal) and source connected to 5V coming from the STBook. With this, I was able to
control the power state of the ESP32 programatically (see the [Software section](#software) on how it is done).

With that done, the next step was design the PCB board that will have everything mounted. That was relatively easy, because there wasn't that many components,
but the hard part was to measure the position of the screw holes and the flat flex cable connector, for everything to align. Version 1 (the one you see
in these pictures) has a small error in the position of the top left hole; the KiCad commited here (version 1.1 or above) should have the corrected position.

The KiCad project can be found under the [kicad](/kicad/STBook_Modem) directory, or you can directly download the Zip file with all the [gerber files](/kicad/STBook_Modem/gerber/STBook_Modem.zip).

I added the rectangular hole in front of the USB connector so an adapter could be fit, when a new firmware is needed in the future and the upgrade cannot be done
over-the-air.

Because the space for the internal modem is no that high, I decided to use a thin PCB, of only 0.8 mm, to have as much space to disipate heat.

This is the list of components, and links to where to buy them, that you need to install in this PCB:

1. ESP32-C3 Supermini Development Board:
   - [Amazon](https://www.amazon.com/dp/B0F12GFHXM?th=1)
   - Note: you need to remove the pre-installed pins, so you can surface mount it to the PCB.
2. IRLML6402TRPBF P-Channel MOSFET:
   - [Mouser](https://www.mouser.com/ProductDetail/942-IRLML6402TRPBF)
3. MMSZ4697-HE3_A-08 Zener diode:
   - [Mouser](https://www.mouser.com/ProductDetail/78-MMSZ4697-HE3_A-08)
   - Note: when installing, be careful with the position: the cathode pin (the one closest to the marked line) should be towards the ESP32.
4. 100 Ohm SMD resistor:
   - [Mouser](https://www.mouser.com/ProductDetail/279-RT73F1J100RBTD)
5. 11 pins flat flex cable connector:
   - [Mouser](https://www.mouser.com/ProductDetail/538-52271-1179)
6. 11 pins 3cm flat flex cable:
   - [Mouser](https://www.mouser.com/ProductDetail/640-1011A0030C4084T)
7. Two M1.7 x 4mm carbon steel, nickel plated screws:
   - I bought a set of many different sizes in Amazon, to find out the right one. I imagine you can buy just two screws in a specialized store.
8. (Optional) USB C 90 degress adapter:
   - [Amazon](https://www.amazon.com/dp/B0FWC7RHS8)

I used a hot plate for soldering (thanks to my wife! :smiling_face_with_three_hearts:) the MOSFET, the resistor, the diode and the FFC connector; I used the soldering
iron for the ESP32 and to reinforce the sides of the FFC connector (because these will have to mechanically hold the connector).

Because the PCB does not have a support on the bottom left corner, I glued a little square (1 cm x 1 cm) of 2 mm thick EVA foam under the PCB, in that corner.

## Firmware

https://github.com/bozimmerman/Zimodem

## Software

## Installation

## Using it

## Thanks
