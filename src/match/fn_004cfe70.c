// MATCH: exact
// Oracle function at virtual address 0x004cfe70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca184;
extern unsigned char DAT_005ca188;
extern short DAT_006dc7e0;
extern unsigned int DAT_00715090;
int FUN_00406e20(byte param_1);
int FUN_00419450(int param_1,int param_2,undefined1 param_3);
int FUN_00426e40(undefined4 param_1,int param_2);
int FUN_004c3df0(void);
int FUN_004cf780(void);

void FUN_004cfe70(void)

{
  if (DAT_00715090 == 0) {
    FUN_00406e20(4);
    if ((&DAT_005ca180)[(uint)DAT_005ca094 * 0x2c] == '\x11') {
      FUN_00419450((int)DAT_006dc7e0,*(undefined4 *)(&DAT_005ca184 + (uint)DAT_005ca094 * 0x2c),
                   *(undefined4 *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c));
    }
    else {
      FUN_00426e40((byte)(&DAT_005ca180)[(uint)DAT_005ca094 * 0x2c] - 9,(int)DAT_006dc7e0);
    }
    FUN_004c3df0();
  }
  else {
    FUN_004cf780();
  }
}
