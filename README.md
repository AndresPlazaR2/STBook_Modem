# Atari STBook WiFi Modem

I have a fascination with Atari computers (whatever 8 or 16 bits), and I would have loved to work at Atari (Corp. or Inc.).
Of course that's not possible, so the next best thing is to create some hardware and software for these beloved computers.

![Two Atari STBook side by side.](/images/two_stbook.jpg)

I'm fortunate to own two(!) Atari STBook computers, that I have been able to repair (see [Exxos Forum](https://www.exxosforum.co.uk/forum/viewtopic.php?t=7118))
and are fully functional. Obviously, the next step was to make some hardware for them. :-)

To make it more functional, I thought a WiFi modem was a good idea. The STBook was designed with space to install an internal modem (under the Vector pad),
but none was designed or sold. So, I went and designed an internal WiFi modem for the Atari STBook.

![Internal WiFi modem](/images/modem2_white_bg.jpg)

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

The _Modem On_ signal is connected to the internal [MAX241 chip](/docs/MAX241E.pdf) (this chip provides the signal translation for the RS232 port in the back): when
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
in these pictures) has a small error in the position of the top left hole; the KiCad commited here (version 1.0b or above) should have the corrected position.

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

![Hot plate soldering](/images/hot_plate_soldering.jpg)

I used a hot plate for [soldering](https://youtube.com/shorts/IjAesudF9e8) (thanks to my wife! :smiling_face_with_three_hearts:) the MOSFET, the resistor, the diode and the FFC connector; I used the soldering
iron for the ESP32 and to reinforce the sides of the FFC connector (because these will have to mechanically hold the connector).

Because the PCB does not have a support on the bottom left corner, I glued a little square (1 cm x 1 cm) of 2 mm thick EVA foam under the PCB, in that corner.

## Firmware

For the firmware in the ESP32 I used [Bo Zimmerman's Zimodem](https://github.com/bozimmerman/Zimodem), because it already has support for the ESP32-C3, implements a
SSH client as a `ATDS` command and it seems that, eventually, will support SLIP (although I'm not sure that it will be useful for the STBook, because with 1 Mb of RAM
it is difficult to have a good TCP/IP stack).

As of December 2025, Zimodem is on version 4.0.2; that's the one I used with a few modification:

1. `zimodem.ino`:
   - Modified the default baud rate to 19200 (maximum allowed in the STBook)
   - Declared explicitly the TX and RX pins for the ESP32-C3
   - Disabled CBM modem code
2. `zcommand.ino` and `zprint.ino` (Optional):
   - Declared string as `(char*)` to avoid warning message at compile time

You can find these 3 files in the [firmware](/firmware) directory.

If you prefer just flash the binaries directly, download the 4 `*.bin` files from [/firmware], download the `esptool` tool, connect the ESP32-C3 to your computer and run:
```
esptool --chip esp32c3 --port /dev/ttyACM0 --baud 921600 write-flash 0x0 zimodem.ino.bootloader.bin 0x8000 zimodem.ino.partitions.bin 0xe000 boot_app0.bin 0x10000 zimodem_4.0.2_Atari_STBook.bin
```
(of course, change the `--port` value to the one in your setup)

## Software

The last piece of this puzzle is the program the allows to enable/disable the internal modem (and do the oposite to the MAX241 chip).

The _Modem On_ line is controlled by the Combo chip, pin `JOYWE` (see page 4 of the [STBook schematics](/docs/STBook_Schematic_3-18-1992.pdf)). I could not find clear
documentation on how to control that line, so after some digging I found the [schematics of the Combo chip](/docs/STBook_Combo_Chip_ST4081S.pdf): on page 10 you can
see `JOYWE` is controlled by the `JOYSEL` signal, and that one (page 3) is linked to memory address `0xFF9202`. At that moment I realized that the STe also use a
Combo chip and there is some documentation about handling the joystick, so I was able to find that writing the value `0xFFF7` to that address would bring _Modem On_
to the high state; reading the values from that address would bring that line to low (remember, the line to the internal modem is _/Modem On_).

I wrote this little program in Pure C. You can find the code in the [source](/software/source) directory, the binary and resource files in the [binary](/software/binary),
and there is also available a [ST disk image](/software/internal_modem.st) with the binary and the code.

## Installation

To install the modem:

1. Disconnect all power (power supply and battery) from the STBook.

2. On the back left side of the STBook, carefully (but with some force) slide the securing piece for the Vector pad.

![Removal of the Vector pad securing piece](/images/modem_port_removal.jpg)

3. Remove the Vector pad lifting the right side, moving the pad a few millimeters to the left (to desengage the tabs on the right) and resting the pad, upside down, on the
keyboard (be very careful with the flexible cable).

![Removal of the Vector pad](/images/vector_pad_removal.jpg)

4. In the STBook motherboard, identify the internal modem connector (brown, next to the Vector pad connector) and open it by moving it back and the lift it.

![Opening of the modem connector](/images/ffc_connector_opening.jpg)

5. On the internal modem, pull the front part of the connector (brown), insert the flat cable (check that goes as much as possible) and push the front part of the
connector, to secure the cable.

![FFC installation on modem](/images/ffc_installation_1.jpg)

6. Insert (as much as possible) the other end of the flat cable into the modem connector of the STBook, and push down and back to close it.

![FFC installation on STBook](/images/ffc_installation_2.jpg)

7. The modem should be resting in its space. Use the two screw to secure the modem.

![Screw modem](/images/modem_secured.jpg)

8. Carefully install back the Vector pad and slide back the securing piece.

![Securing piece back](/images/modem_port.jpg)

## Using it

1. Start the `intmodem.prg` program and, in the main screen, select `Enable`. This will turn on the modem, and disable the RS232 port in the back
of the computer (in reality, it only disables the receive capabilities of it).

![Main menu](/images/software_main.jpg)

2. You should see the `Modem Enabled` message. Press `Return`.

![Modem enabled](/images/software_enabled.jpg)

2. Start a terminal software of your choice (I like Taz). The modem starts an 19200 bauds, 8N1.

3. The WiFi modem uses AT commands. These are some to start, but you can find the full list [in Zimodem repo](https://github.com/bozimmerman/Zimodem):
   - `AT+CONFIG` to setup your WiFi configuration and other things. If you want to add entries to the addressbook, do it from here because the `ATP` command does not work well (at least for me).
   - `ATI` to see information about the modem, including if it is connected to the wireless network.
   - `ATD"[HOSTNAME]:[PORT]"` to telnet to a hostname. The port parameter is not optional.
   - `ATDS"[NAME]:[PASS]@[HOSTNAME]:[PORT]"` to SSH to a hostname. Name, password and port are not optional.
   - `ATDnnnn` to dial an entry from the phonebook.

4. If the STBook goes in full sleep mode (not just the screen off), you will need to turn on the modem again.

5. To turn off the modem, you can start the `intmodem.prg` program again and select `Disable`, or just turn off the STBook.

## Acknowledgements

My wife and my daughter have had infinte patience with me about my Atari computer fascination, in general, and in particular with my obsession with the STBook.
So a big thanks to them!

Robert Tercsi for all his help and knowledge about the STBook.

Tracy Hall (the designer of the STBook) for answering some questions and help me figure out some intricacies of this beautiful machine.
