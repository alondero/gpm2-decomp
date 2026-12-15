// MATCH: exact
// Oracle function at virtual address 0x004f5250. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0058abc0;
extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_00590106;
extern unsigned char DAT_0059010a;
extern unsigned char DAT_0059010e;
extern unsigned int DAT_00695f00;
extern unsigned int _DAT_0066d264;
int FUN_0044e090(HDC param_1);
int FUN_004810e0(void);
int FUN_00481250(void);
int FUN_004823f0(undefined4 param_1,int param_2);
int FUN_004f50e0(int param_1);
int FUN_004f51e0(int param_1);
int FUN_004f58c0(int param_1);
int FUN_00532960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);


void FUN_004f5250(int param_1)

{
  if (param_1 != 0) {
    FUN_0044e090(*(undefined4 *)((int)&DAT_00590106 + param_1 * 0x555a));
    GlobalFree(*(HGLOBAL *)(&DAT_0059010e + param_1 * 0x555a));
    *(undefined4 *)(&DAT_0059010e + param_1 * 0x555a) = 0;
    *(undefined4 *)(&DAT_0059010a + param_1 * 0x555a) = 0;
    DestroyWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
    *(undefined4 *)(&DAT_0058abc8 + param_1 * 0x555a) = 0;
    *(undefined4 *)((int)&DAT_0058abcc + param_1 * 0x555a) = 0;
    switch(*(undefined4 *)(&DAT_0058abc0 + param_1 * 0x555a)) {
    case 3:
      FUN_004f51e0(FUN_004f58c0(7));
      FUN_00532960(0,0,0xe,1,0);
      break;
    case 1:
      _DAT_0066d264 = 0;
      FUN_004810e0();
      FUN_00532960(0,0,0xe,4,0);
      break;
    case 6:
      FUN_00532960(0,0,0xe,2,0);
      break;
    case 5:
      FUN_00532960(0,0,0xe,3,0);
      break;
    case 7:
      FUN_004f51e0(FUN_004f58c0(3));
      FUN_00532960(0,0,0xe,5,0);
      break;
    case 2:
    case 4:
      break;
    }
    FUN_004f50e0(0);
    if (((DAT_00695f00 == FUN_00481250) && (1 <= *(int *)(&DAT_0058abc0 + param_1 * 0x555a))) &&
       (*(int *)(&DAT_0058abc0 + param_1 * 0x555a) <= 6)) {
      FUN_004823f0(0xff,1);
    }
  }
}
