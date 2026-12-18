// MATCH: exact
// Oracle function at virtual address 0x004082b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0053e004;
extern unsigned int DAT_0053e008;
extern unsigned int DAT_0053e010;
extern int DAT_006f7380;
extern unsigned char DAT_0071509c;

void FUN_004082b0(int param_1,int param_2,int param_3,int param_4,byte param_5)

{
  if (((param_5 & 2) == 2) || (DAT_0071509c > 1)) {
    DAT_0071509c = 0;
    BitBlt(DAT_006f7380,param_1,param_2,param_3,param_4,DAT_0053e010,0,0,0xcc0020);
    DAT_0053e004 = SelectObject(DAT_0053e010,DAT_0053e008);
    DeleteObject(DAT_0053e004);
    DeleteDC(DAT_0053e010);
  }
  if ((param_5 & 1) == 1) {
    DAT_0071509c++;
    DAT_0053e010 = CreateCompatibleDC(DAT_006f7380);
    DAT_0053e004 = CreateCompatibleBitmap(DAT_006f7380,param_3,param_4);
    DAT_0053e008 = SelectObject(DAT_0053e010,DAT_0053e004);
    BitBlt(DAT_0053e010,0,0,param_3,param_4,DAT_006f7380,param_1,param_2,0xcc0020);
  }
  if (((param_5 & 2) == 2) || ((param_5 & 4) == 4)) {
    DAT_0053e004 = SelectObject(DAT_0053e010,DAT_0053e008);
    DeleteObject(DAT_0053e004);
    DeleteDC(DAT_0053e010);
  }
}
