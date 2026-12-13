// MATCH: exact
// Oracle function at virtual address 0x00414580. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb88;
extern short DAT_006dc7e0;

uint FUN_00414580(int param_1)

{
  uint local_3c [14];
  
  local_3c[0xd] = (uint)(byte)(&DAT_006adb88)[param_1 * 0xae];
  if (local_3c[0xd] == 99) {
    local_3c[0] = 6;
    local_3c[1] = 10;
    local_3c[2] = 0xe;
    local_3c[3] = 0x11;
    local_3c[4] = 0x12;
    local_3c[5] = 0x20;
    local_3c[6] = 0x21;
    local_3c[7] = 0x22;
    local_3c[8] = 0x23;
    local_3c[9] = 0x24;
    local_3c[10] = 0x25;
    local_3c[0xb] = 0x2b;
    local_3c[0xc] = 0x2c;
    if (((byte)(&DAT_006adb21)[param_1 * 0xae] < 0xd) &&
       ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[param_1 * 0xae] * 0xe78] != '\x02')) {
      local_3c[0xd] =
           (uint)(byte)(&DAT_0069eb33)[(uint)(byte)(&DAT_006adb21)[param_1 * 0xae] * 0xe78];
    }
    else {
      local_3c[0xd] = (uint)(byte)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78];
    }
    local_3c[0xd] = local_3c[local_3c[0xd]];
  }
  return local_3c[0xd];
}
