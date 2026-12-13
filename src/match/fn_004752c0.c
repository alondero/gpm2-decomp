// MATCH: exact
// Oracle function at virtual address 0x004752c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069f51a;
extern unsigned char DAT_0069f59a;
int memset();

void FUN_004752c0(int param_1,int param_2,int param_3)

{
  if (param_2 <= 2) {
    if (param_2 == 1) {
      memset((&DAT_0069eb30 + param_1 * 0xe78) + 0xa6a,0,0x80);
    }
    memset((&DAT_0069eb30 + param_1 * 0xe78) + 0x9ea,0,0x80);
  }
  else {
    *(int *)(&DAT_0069f51a + param_1 * 0xe78 + param_2 * 4) =
         *(int *)(&DAT_0069f51a + param_1 * 0xe78 + param_2 * 4) + param_3;
    *(int *)(&DAT_0069f59a + param_1 * 0xe78 + param_2 * 4) =
         *(int *)(&DAT_0069f59a + param_1 * 0xe78 + param_2 * 4) + param_3;
  }
}
