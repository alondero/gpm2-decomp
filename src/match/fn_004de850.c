// MATCH: exact
// Oracle function at virtual address 0x004de850. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define abs abs_hidden
#include <windows.h>
#undef abs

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

extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern short DAT_00645d02;
extern unsigned int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_004d7290(void);
int FUN_004d7f60(void);
int FUN_004de6b0(int param_1);
int abs();

void FUN_004de850(void)

{
  switch (DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    *(short *)(&DAT_005beb90 + (uint)DAT_005c9488 * 0x2a + (uint)DAT_005c9489 * 0xb7c) =
         -abs((int)*(short *)(&DAT_005beb90 +
                             (uint)DAT_005c9488 * 0x2a + (uint)DAT_005c9489 * 0xb7c));
    FUN_004de6b0(DAT_005c9489);
  case 2:
    if (DAT_00645d02 == 10) {
      FUN_004d7f60();
    }
    else {
      FUN_004d7290();
    }
    break;
  }
}
