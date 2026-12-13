// MATCH: exact
// Oracle function at virtual address 0x0043cad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005c80e0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069eb45;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f98a;
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
int rand();

void FUN_0043cad0(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
    if ((&DAT_0069eb3b)[local_8 * 0xe78] == '\x01') {
      (&DAT_0069eb50)[local_8 * 0xe78] = 5;
      (&DAT_0069eb44)[local_8 * 0xe78] = 5;
      (&DAT_0069eb45)[local_8 * 0xe78] = 5;
      (&DAT_0069eb3c)[local_8 * 0xe78] = 5;
      (&DAT_0069eb48)[local_8 * 0xe78] = 5;
      *(undefined2 *)(&DAT_005c80e0 + local_8 * 2) = 0;
      if ((&DAT_0069f98a)[local_8 * 0xe78] != '\0') {
        FUN_004de2e0(local_8,0,0xe,4,(rand() * 5) / 0x7fff,-1);
        FUN_004de2e0(local_8,0,0xe,1,(rand() * 5) / 0x7fff,-1);
        FUN_004de2e0(local_8,0,0xe,0,(rand() * 5) / 0x7fff,-1);
        FUN_004de2e0(local_8,0,8,0,(rand() * 5) / 0x7fff,-1);
      }
    }
  }
}
