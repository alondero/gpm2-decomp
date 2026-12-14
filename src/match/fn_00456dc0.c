// MATCH: exact
// Oracle function at virtual address 0x00456dc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4781;
extern unsigned char DAT_006b4782;
extern unsigned char DAT_006b4783;
extern unsigned char DAT_006b4784;
extern unsigned char DAT_006b4785;
extern unsigned char DAT_006b4786;
extern unsigned char DAT_006b4787;
extern unsigned char DAT_006b4788;
extern unsigned char DAT_006b4789;
extern unsigned char DAT_006b478a;
extern unsigned char DAT_006b478b;
extern unsigned char DAT_006b478c;
extern unsigned char DAT_006b478d;
extern unsigned char DAT_006b478e;
extern unsigned char DAT_006b478f;
extern unsigned char DAT_006b4790;
extern unsigned char DAT_006b4791;
extern unsigned char DAT_006b4792;

int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5)

{
  undefined *local_8;

  switch(param_3) {
  case 0:
    local_8 = &DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90;
    break;
  case 1:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 1);
    break;
  case 2:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 2);
    break;
  case 3:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 3);
    break;
  case 4:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 4);
    break;
  case 5:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 5);
    break;
  case 6:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 6);
    break;
  case 8:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 7);
    break;
  case 7:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 8);
    break;
  case 9:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 9);
    break;
  case 10:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 10);
    break;
  case 0xb:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 11);
    break;
  case 0xc:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 12);
    break;
  case 0xd:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 13);
    break;
  case 0xe:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 14);
    break;
  case 0xf:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 15);
    break;
  case 0x10:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 16);
    break;
  case 0x11:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 17);
    break;
  case 0x12:
    local_8 = (undefined *)((int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90) + 18);
    break;
  }
  if (param_5 == 1) {
    *local_8 = param_4;
  }
  return *local_8;
}
