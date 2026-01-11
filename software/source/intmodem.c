/* Atari STBook internal WiFi modem management.
   Version 1.0
   Written by Andres Plaza
   https://github.com/AndresPlazaR2/STBook_Modem
   GNU GPL v3.0 */

#include <aes.h>
#include <stdio.h>
#include <tos.h>
#include <vdi.h>

#include "intmodem.h"

static long enable_int_modem(void) {
	short *p = (short *)(JOY_PNTR);

	*p = 0xFFF7;

	return (long)1;
}

static long disable_int_modem(void) {
	short *p = (short *)(JOY_PNTR);

	return (long)(*p);
}

int main (void) {
	int button;
	GRECT win;

	/* Initialize AES */
	if (appl_init() == -1) {
		printf("ERROR: Cannot initialize AES\n");
		return 1;
	}

	/* Hide the non-existent menu */
	menu_bar(0L, 0);

	/* Load resource file with the dialog box */
	if (!rsrc_load("\INTMODEM.RSC")) {
		form_alert(1, "[3][INTMODEM.RSC missing!][Exit]");
		appl_exit();
		return 1;
	}

	rsrc_gaddr(R_TREE, TREE1, &dialog);

	/* Calculate dialog size */
	form_center(dialog, &win.g_x, &win.g_y, &win.g_w, &win.g_h);
	form_dial(FMD_START, 0, 0, 0, 0, win.g_x, win.g_y, win.g_w, win.g_h);

	/* Draw dialog inside the small window */
	objc_draw(dialog, ROOT, MAX_DEPTH, win.g_x, win.g_y, win.g_w, win.g_h);

	/* Handle dialog */
	button = form_do(dialog, 0);
	button &= 0x7FFF;

	dialog[button].ob_state &= ~SELECTED;

	form_dial(FMD_FINISH, 0, 0, 0, 0, win.g_x, win.g_y, win.g_w, win.g_h);

	/* Action */
	switch (button) {
		case ENABLE:
#if CHANGE_HW
			Supexec(enable_int_modem);
#endif
			form_alert(1, "[1][Modem Enabled][OK]");
			break;
		case DISABLE:
#if CHANGE_HW
			Supexec(disable_int_modem);
#endif
			form_alert(1, "[1][Modem Disabled][OK]");
			break;
		default:
			break;
	}

	form_dial(FMD_FINISH, 0, 0, 0, 0, win.g_x, win.g_y, win.g_w, win.g_h);

	/* Cleanup */
	rsrc_free();
	appl_exit();

	return 0;
}