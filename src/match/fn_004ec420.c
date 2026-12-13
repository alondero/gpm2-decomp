// MATCH: exact
// Oracle function at virtual address 0x004ec420. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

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

extern unsigned char DAT_005b0b10;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb52;
extern unsigned char DAT_006adb5a;
undefined4 FUN_00511610(uint *param_1,uint *param_2);
int qsort();

void FUN_004ec420(void)

{
  int local_1dc;
  byte abStack_1d8 [464];
  int local_8;
  
  DAT_0069c994 = 0;
  for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
    abStack_1d8[local_8 * 6] = (byte)local_8;
    *(uint *)((int)&local_1dc + local_8 * 6) =
         0xffffff - (uint)*(ushort *)(&DAT_006adb5a + local_8 * 0xae);
    if ((&DAT_006adb52)[local_8 * 0xae] != '\0') {
      *(int *)((int)&local_1dc + local_8 * 6) =
           *(int *)((int)&local_1dc + local_8 * 6) + -0x14;
      DAT_0069c994 = DAT_0069c994 + 1;
    }
  }
  qsort(&local_1dc,0x4e,6,FUN_00511610);
  for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
    *(undefined **)(&DAT_005b0b10 + local_8 * 4) =
         &DAT_006adb20 + (uint)abStack_1d8[local_8 * 6] * 0xae;
  }
}
