// MATCH: exact
// Oracle function at virtual address 0x004b3bb0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern unsigned int DAT_005caf60;
extern unsigned int DAT_0061b258;
extern short DAT_0069eb24;
extern char s_play_main_tune_music_007194a8[];
int FUN_004b3530(int param_1);
int FUN_004b81e0(void);
int rand();

void FUN_004b3bb0(void)

{
  
  DAT_0061b258 = (uint)((rand() * 0x14) / 0x7fff == 0);
  switch(DAT_0069eb24 & 7) {
  case 0:
    if (DAT_005caf60 != 9) {
      FUN_004b3530(9,0);
    }
    break;
  case 1:
    if (DAT_005caf60 != 0xc) {
      FUN_004b3530(0xc,0);
    }
    break;
  case 2:
    if (DAT_005caf60 != 0xd) {
      FUN_004b3530(0xd,0);
    }
    break;
  case 3:
    if (DAT_005caf60 != 0x10) {
      FUN_004b3530(0x10,0);
    }
    break;
  case 4:
    if (DAT_005caf60 != 0xb) {
      FUN_004b3530(0xb,0);
    }
    break;
  case 5:
    if (DAT_005caf60 != 10) {
      FUN_004b3530(10,0);
    }
    break;
  case 6:
    if (DAT_005caf60 != 0xf) {
      FUN_004b3530(0xf,0);
    }
    break;
  default:
    if (DAT_005caf60 != 0xe) {
      FUN_004b3530(0xe,0);
    }
    break;
  }
  FUN_004b81e0(s_play_main_tune_music_007194a8);
}
