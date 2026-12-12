// MATCH: exact
// Oracle function at virtual address 0x0040ae50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715404;
int FUN_0040afc0(uint param_1,uint param_2,uint param_3,uint param_4);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0040ae50(int param_1)

{
  if ((param_1 != 9999) && (DAT_00715404 != param_1)) {
    if (DAT_00715404 != 9999) {
      FUN_0040afc0(*(int *)(&DAT_00713d50 + DAT_00715404 * 0x14) + 1,
                   *(undefined4 *)(&DAT_00713d54 + DAT_00715404 * 0x14),
                   *(int *)(&DAT_00713d58 + DAT_00715404 * 0x14) + -1,
                   *(undefined4 *)(&DAT_00713d5c + DAT_00715404 * 0x14));
      FUN_0044d670(*(int *)(&DAT_00713d50 + DAT_00715404 * 0x14) + 1,
                   *(undefined4 *)(&DAT_00713d54 + DAT_00715404 * 0x14),
                   *(int *)(&DAT_00713d58 + DAT_00715404 * 0x14) + -1,
                   *(undefined4 *)(&DAT_00713d5c + DAT_00715404 * 0x14));
    }
    if (param_1 < 0xf) {
      DAT_00715404 = param_1;
      FUN_0040afc0(*(int *)(&DAT_00713d50 + param_1 * 0x14) + 1,
                   *(undefined4 *)(&DAT_00713d54 + param_1 * 0x14),
                   *(int *)(&DAT_00713d58 + param_1 * 0x14) + -1,
                   *(undefined4 *)(&DAT_00713d5c + param_1 * 0x14));
      FUN_0044d670(*(int *)(&DAT_00713d50 + param_1 * 0x14) + 1,
                   *(undefined4 *)(&DAT_00713d54 + param_1 * 0x14),
                   *(int *)(&DAT_00713d58 + param_1 * 0x14) + -1,
                   *(undefined4 *)(&DAT_00713d5c + param_1 * 0x14));
    }
  }
}
