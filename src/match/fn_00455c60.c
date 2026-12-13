// MATCH: exact
// Oracle function at virtual address 0x00455c60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47a2;
extern unsigned char DAT_006b47a4;
extern unsigned char DAT_006b47a6;
extern unsigned char DAT_006b47aa;

void FUN_00455c60(void)

{
  int divisor;
  int index;
  
  index = 0;
  divisor = 100 / (*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) + -1);
  for (; index < *(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
      index = index + 1) {
    *(short *)(&DAT_006b479c + DAT_0069c994 * 0x1b0 + (&index)[0] * 2 + DAT_0069c998 * 0x90) =
         (index + 1) * divisor;
  }
  if (*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) == 7) {
    *(undefined2 *)(&DAT_006b47a2 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x43;
    *(undefined2 *)(&DAT_006b47a4 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x53;
    *(undefined2 *)(&DAT_006b47a6 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) = 0x61;
  }
}
