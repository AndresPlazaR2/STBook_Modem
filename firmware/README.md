
Zimodem by Bo Zimmerman
version 4.0.2 https://github.com/bozimmerman/Zimodem/tree/4.0.2

only modifications:

25,25c25,25
< #define INCLUDE_CBMMODEM false  // ESP32 only, 1650, 1660, 1670, and Pulse Dialing support
---
> #define INCLUDE_CBMMODEM true  // ESP32 only, 1650, 1660, 1670, and Pulse Dialing support
80c80
< #define DEFAULT_BAUD_RATE 19200
---
> #define DEFAULT_BAUD_RATE 1200
120,121d119
< #  define DEFAULT_PIN_TXD GPIO_NUM_21
< #  define DEFAULT_PIN_RXD GPIO_NUM_20

other minor changes for cleanup.
