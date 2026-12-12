// MATCH: exact
// Oracle function at virtual address 0x004c1b80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eeb4;
extern unsigned char DAT_0069f14a;
extern unsigned char DAT_0069f14e;

void FUN_004c1b80(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  iVar1 = (param_2 + 1) * param_3 * 0x14;
  *(int *)(&DAT_0069f14a + param_1 * 0xe78) =
       *(int *)(&DAT_0069f14a + param_1 * 0xe78) -
       (*(short *)(&DAT_0069eeb4 + param_1 * 0xe78) * iVar1) / 100;
  *(int *)(&DAT_0069f14e + param_1 * 0xe78) =
       *(int *)(&DAT_0069f14e + param_1 * 0xe78) -
       ((100 - *(short *)(&DAT_0069eeb4 + param_1 * 0xe78)) * iVar1) / 100;
  if (*(int *)(&DAT_0069f14a + param_1 * 0xe78) < 0) {
    *(undefined4 *)(&DAT_0069f14a + param_1 * 0xe78) = 0;
  }
  if (*(int *)(&DAT_0069f14e + param_1 * 0xe78) < 0) {
    *(undefined4 *)(&DAT_0069f14e + param_1 * 0xe78) = 0;
  }
}
