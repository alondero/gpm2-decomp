// MATCH: exact
// Oracle function at virtual address 0x004f50e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned int DAT_006973d4;
extern unsigned int DAT_006e5710;
extern unsigned int DAT_00715000;
int FUN_004f81f0(int param_1);

void FUN_004f50e0(int param_1)

{
  if ((*(int *)((int)&DAT_0058abcc + param_1 * 0x555a) != 0) &&
     (*(int *)(&DAT_0058abc8 + param_1 * 0x555a) != 0)) {
    if ((DAT_00715000 != (HWND)0x0) && (DAT_006e5710 != 0)) {
      SetWindowLongA(DAT_00715000,-4,DAT_006973d4);
      SendMessageA(DAT_00715000,0x112,0xf060,0);
      DAT_00715000 = (HWND)0x0;
    }
    BringWindowToTop(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
    SetActiveWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
    FUN_004f81f0(param_1);
  }
}
