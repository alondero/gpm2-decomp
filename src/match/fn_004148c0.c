// MATCH: exact
// Oracle function at virtual address 0x004148c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT12(x) ((char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern short DAT_00645d02;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00412a40(void);
int FUN_004148b0(void);
int FUN_00414a10(void);
int FUN_00416830(void);
int FUN_00416e20(void);
int FUN_0044ead0(undefined4 param_1);
int FUN_004cf3d0(void);

void FUN_004148c0(void)

{
  int bVar1;
  
  bVar1 = true;
  switch(DAT_00717610) {
  case 0:
    bVar1 = false;
    if (DAT_00645d02 == 10) {
    }
    else {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    do {
      DAT_006e8b04++;

      if (DAT_006e8b04 == 0xd) {
        DAT_006e8b04 = 0;
      }
    } while ((&DAT_0069eb3b)[DAT_006e8b04 * 0xe78] == '\x02');
    FUN_004148b0();
    FUN_00416e20();
    break;
  case 2:
    bVar1 = false;
    FUN_00416830();
    break;
  case 3:
    if (DAT_00645d02 == 10) {
      FUN_004cf3d0();
    }
    else {
      FUN_00412a40();
    }
    bVar1 = false;
    break;
  case 4:
  case 5:
  case 6:
    DAT_0069c998 = DAT_00717610 + -4;
    FUN_00414a10();
    bVar1 = false;
    break;
  }
  if (bVar1 == 1) {
    FUN_0044ead0(0);
  }
}
