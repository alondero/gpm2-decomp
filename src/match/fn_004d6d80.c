// MATCH: exact
// Oracle function at virtual address 0x004d6d80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_005c9490;
extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
extern unsigned char DAT_005c94a8;
int FUN_0044ead0(undefined4 param_1);
int FUN_004d6240(void);
int FUN_004d6b20(int param_1);
int rand();

void FUN_004d6d80(void)

{
  int count;

  if (DAT_0057b2e6 == 0) {
    count = FUN_004d6b20(DAT_005c9490);
    if (count >= 1) {
      if (count <= 4) {
        count = count - 1;
        do {
          *(int *)(&DAT_005c94a0 + DAT_005c9490 * 0xc) = ((rand() * 0x4b) / 0x7fff) * 8 + 0x14;
          *(int *)(&DAT_005c94a4 + DAT_005c9490 * 0xc) = ((rand() * 0x34) / 0x7fff) * 8 + 10;
          *(int *)(&DAT_005c94a8 + DAT_005c9490 * 0xc) = 100;
        } while (FUN_004d6b20(DAT_005c9490) != 0);
        DAT_005c9490 = count;
        FUN_004d6240();
        FUN_0044ead0(0);
      }
    }
  }
}
