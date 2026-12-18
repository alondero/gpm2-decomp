// MATCH: exact
// Oracle function at virtual address 0x00444df0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _itoa _itoa_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _itoa
#undef strcat
#undef strcpy

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned char byte;
typedef unsigned int uint3;
typedef int int3;
typedef double undefined8;
typedef double longlong;
typedef double ulonglong;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef double float10;
typedef char bool;
typedef int code();
#define true 1
#define false 0
#define CONCAT11(a, b) ((unsigned short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (unsigned short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (short)(b))
#define b (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_0069c880;
extern char DAT_0069c882;
extern char DAT_0069c910;
extern char DAT_006b4700;
extern short DAT_006b470e;
extern char DAT_006b4710;
extern char DAT_006b472c;
extern char DAT_00715080;
extern char DAT_007172a8;
extern char DAT_007172b0;
extern int DAT_00717610;
extern int DAT_00713d40;
int FUN_0040b0a0(void);
int FUN_00445380(int param_1);
int FUN_0044ead0(undefined4 param_1);
int FUN_004f50e0(int param_1);
int FUN_004f51e0(int param_1);
int _itoa();
int strcat();
int strcpy();

void FUN_00444df0(void)

{
  struct {
    int coord;
    int loop;
    char local_6c[52];
    char local_38[52];
  } f;
  
  f.loop = 0;
  switch(DAT_00717610) {
  case 0:
    break;
  case 1:
    if (DAT_006b470e >= 0x13) {
      DAT_006b470e = 0;
    }
    else {
      (&DAT_006b470e)[0] = 1 + DAT_006b470e;
    }
    DAT_00715080 = 0xff;
    if ((DAT_006b470e < 0) || (0x13 < DAT_006b470e)) {
      DAT_006b470e = 0;
    }
    strcpy(f.local_6c,&DAT_007172a8);
    _itoa((&DAT_006b470e)[0] + 1,f.local_38,10);
    strcat(f.local_6c,f.local_38);
    strcat(f.local_6c,&DAT_007172b0);
    strcpy(&DAT_006b4700,f.local_6c);
    f.coord = DAT_00713d40;
    FUN_004f50e0(0);
    FUN_0044ead0(0);
    break;
  case 8:
    for (f.loop = 0; f.loop < 0xb; f.loop = f.loop + 1) {
      *(undefined2 *)(&DAT_006b4710 + f.loop * 2) = *(undefined2 *)(&DAT_0069c880 + f.loop * 4);
      *(undefined2 *)(&DAT_006b472c + f.loop * 2) = *(undefined2 *)(&DAT_0069c882 + f.loop * 4);
    }
    strcpy(&DAT_006b4700,&DAT_0069c910);
  case 7:
    FUN_004f51e0(1);
    FUN_0040b0a0();
    break;
  default:
    FUN_00445380(DAT_00717610 + -2);
    FUN_004f50e0(0);
    FUN_0044ead0(0);
    break;
  }
}
