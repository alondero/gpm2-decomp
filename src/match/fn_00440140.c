// MATCH: exact
// Oracle function at virtual address 0x00440140. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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

extern unsigned char DAT_0069c950;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006e5720;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e8ef0;
int FUN_0043e580(void);
int FUN_00448940(int param_1,int param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int memcpy();

void FUN_00440140(char param_1,byte param_2)

{
  if (param_1 != -1) {
    if (param_2 < 0xe) {
      (&DAT_006adb2b)[(uint)param_2 - 2 + DAT_0069c998 * 0xae] = param_1;
    }
    else if (param_2 == 0xe) {
      (&DAT_006adb89)[DAT_0069c998 * 0xae] = param_1;
    }
    memcpy(&DAT_006e5720,&DAT_0069c950,0x40);
    DAT_006e8ef0 = 10;
    FUN_00448940(0,(int)param_1);
    FUN_0044d6a0(DAT_006e5724,DAT_006e5728,0xa0,0x20);
    DAT_006e8ef0 = 0xb;
  }
  FUN_0043e580();
}
