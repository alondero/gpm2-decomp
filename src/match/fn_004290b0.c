// MATCH: exact
// Oracle function at virtual address 0x004290b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#include <windows.h>
#undef atoi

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
#define ZEXT24(x) ((unsigned int)(short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_00690a10;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_006adb29;
int atoi();

undefined4 FUN_004290b0(int param_1)

{
  int local_c;
  uint iVar1;
  
  local_c = atoi(&DAT_00690a10 + 0x64);
  if (param_1 >= 0) {
    iVar1 = (uint)(byte)(&DAT_006adb29)[param_1 * 0xae];
  }
  else {
    iVar1 = 0;
  }
  if ((int)((&DAT_0069cf0c)[0] + 1) < (int)((int)DAT_0069eb24 + iVar1)) {
    return 1;
  }
  if ((int)((uint)DAT_0069cf0c + (uint)DAT_0069cf0c) < (int)(DAT_0069eb24 + local_c + iVar1)) {
    return 0;
  }
  return 1;
value_done:
  ;
}
