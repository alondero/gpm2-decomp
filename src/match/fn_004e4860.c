// MATCH: exact
// Oracle function at virtual address 0x004e4860. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb50;
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);

void FUN_004e4860(void)

{
  FUN_004de2e0(0,0,1,3,0,0xffffffff);
  FUN_004de2e0(0,0,1,3,1,0xffffffff);
  FUN_004de2e0(0,0,1,1,0xffffffff);
  FUN_004de2e0(0,0,1,2,10,0xffffffff);
  FUN_004de2e0(0,0,1,4,2,0xffffffff);
  FUN_004de2e0(0,0,1,0,1,1,1,1,1,1,1,1,0xffffffff);
  FUN_004de2e0(0,0,1,5,1,0,0xffffffff);
  FUN_004de2e0(0,0,1,5,1,0xc,0xffffffff);
  FUN_004de2e0(0,0,3,0,0,100,0);
  FUN_004de2e0(0,0,4,0,1,0,0);
  FUN_004de2e0(0,0,4,1,2,0,0);
  FUN_004de2e0(0,0,5,0x14,0,0,0,0xffffffff);
  FUN_004de2e0(0,0,5,0x15,0,0,0,0xffffffff);
  FUN_004de2e0(0,0,6,1,0,0,0,0xffffffff);
  FUN_004de2e0(0,0,6,0,0,0,0,0xffffffff);
  FUN_004de2e0(0,0,7,0,1,0xffffffff);
  FUN_004de2e0(0,0,7,0,0xff,0xffffffff);
  FUN_004de2e0(0,0,8,0,0,0xffffffff);
  FUN_004de2e0(0,0,8,1,0,0xffffffff);
  FUN_004de2e0(0,0,8,2,0,0xffffffff);
  FUN_004de2e0(0,0,9,0,1,0xffffffff);
  FUN_004de2e0(0,0,9,0,100,0xffffffff);
  FUN_004de2e0(0,0,9,0,0,0xffffffff);
  FUN_004de2e0(0,0,10,0,0,0xffffffff);
  FUN_004de2e0(0,0,10,10,0x32,0xffffffff);
  FUN_004de2e0(0,0,10,0x14,0x14,0xffffffff);
  FUN_004de2e0(0,0,0xb,1000,0,0xffffffff);
  FUN_004de2e0(0,0,0xc,0xff,0xff,0xff,0xffffffff);
  FUN_004de2e0(0,0,0xe,0,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,1,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,2,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,3,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,4,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,5,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,6,0,0xffffffff);
  FUN_004de2e0(0,0,0xe,7,0,0xffffffff);
  if (4 < DAT_0069eb50) {
    DAT_0069eb50 = 3;
  }
}
