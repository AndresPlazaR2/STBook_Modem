/* Atari STBook internal WiFi modem management.
   Version 1.0
   Written by Andres Plaza
   https://github.com/AndresPlazaR2/STBook_Modem
   GNU GPL v3.0 */

/* RSC definitions */
#define TREE1              0 	/* TREE - DIALOG */
#define TITLE              2 	/* G_TEXT in (#0) TREE1 */
#define ENABLE             3 	/* G_BUTTON in (#0) TREE1 */
#define DISABLE            4 	/* G_BUTTON in (#0) TREE1 */

/* Pointer to the Combo chip to enable/disable the MAX241 */
#define JOY_PNTR 0xFF9202UL

/* For testing dialog/window behavior but not changing hw */
#define CHANGE_HW 1

OBJECT *dialog;