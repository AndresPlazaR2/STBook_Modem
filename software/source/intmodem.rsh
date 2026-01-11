#define T0OBJ 0
#define FREEBB 1
#define FREEIMG 1
#define FREESTR 11

BYTE *rs_strings[] = {
"STBook Internal Modem Management",
"",
"",
"Enable",
"Disable",
"Enable/disable internal WiFi modem and",
"",
"",
"disable/enable the RS232 port.",
"",
""};

WORD IMAG0[] = {
  0x0, 0x0, 0x1b, 0xb000, 
  0x1b, 0xb000, 0x1b, 0xb000, 
  0x1b, 0xb000, 0x1b, 0xb000, 
  0x1b, 0xb000, 0x3b, 0xb800, 
  0x3b, 0xb800, 0x3b, 0xb800, 
  0x3b, 0xb800, 0x7b, 0xbc00, 
  0x7b, 0xbc00, 0xfb, 0xbe00, 
  0x1f3, 0x9f00, 0x3f3, 0x9f80, 
  0xfe3, 0x8fe0, 0x7fc3, 0x87fc, 
  0x7f83, 0x83fc, 0x7e03, 0x80fc, 
  0x7803, 0x803c, 0x0, 0x0, 
  0x0, 0x0, 0x0, 0x0};

LONG rs_frstr[] = {
0};

BITBLK rs_bitblk[] = {
0L, 4, 24, 0, 0, 1};

LONG rs_frimg[] = {
0};

ICONBLK rs_iconblk[] = {
0};

TEDINFO rs_tedinfo[] = {
0L, 1L, 2L, 3, 6, 0, 0x1180, 0x0, -1, 33,1,
5L, 6L, 7L, 3, 6, 0, 0x1180, 0x0, -1, 39,1,
8L, 9L, 10L, 3, 6, 0, 0x1180, 0x0, -1, 31,1};

OBJECT rs_object[] = {
-1, 1, 6, G_BOX, 0x420, OUTLINED, 0x21100L, 0,0, 44,10,
2, -1, -1, G_IMAGE, NONE, NORMAL, 0x0L, 20,1, 4,2,
3, -1, -1, G_TEXT, FL3DBAK, NORMAL, 0x0L, 6,3, 33,1,
4, -1, -1, G_BUTTON, 0x205, NORMAL, 0x3L, 8,8, 8,1,
5, -1, -1, G_BUTTON, 0x205, NORMAL, 0x4L, 28,8, 8,1,
6, -1, -1, G_TEXT, FL3DBAK, NORMAL, 0x1L, 3,5, 38,1,
0, -1, -1, G_TEXT, 0x420, NORMAL, 0x2L, 3,6, 30,1};

LONG rs_trindex[] = {
0L};

struct foobar {
	WORD	dummy;
	WORD	*image;
	} rs_imdope[] = {
0, &IMAG0[0]};

#define NUM_STRINGS 11
#define NUM_FRSTR 0
#define NUM_IMAGES 1
#define NUM_BB 1
#define NUM_FRIMG 0
#define NUM_IB 0
#define NUM_CICONBLK 0
#define NUM_TI 3
#define NUM_OBS 7
#define NUM_TREE 1

BYTE pname[] = "INTMODEM.RSC";