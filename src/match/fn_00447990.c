// MATCH: exact
// Oracle function at virtual address 0x00447990. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069df02;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4a;
extern unsigned char DAT_0069eb4b;
extern unsigned char DAT_0069eb4c;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f98a;
undefined4 FUN_004f1b20(int param_1,int param_2);

void FUN_00447990(void)

{
  int local_20;
  int local_1c [5];
  int local_8;
  
  local_1c[0] = 0;
  local_1c[1] = 0;
  local_1c[2] = 0;
  local_1c[3] = 0;
  local_1c[4] = 0;
  for (local_20 = 0; local_20 < 0xd; local_20 = local_20 + 1) {
    if (((&DAT_0069eb3b)[local_20 * 0xe78] == '\0') || ((&DAT_0069f98a)[local_20 * 0xe78] == '\0'))
    {
      local_8 = (int)(uint)(byte)(&DAT_0069f2a3)[local_20 * 0xe78] >> 1;
      while (local_1c[local_8] >= 4) {
        if (local_8 == 4) {
          local_8 = 0;
        }
        else {
          local_8 = local_8 + 1;
        }
      }
      if ((&DAT_0069eb35)[local_20 * 0xe78] != '\x10') {
        (&DAT_0069eb48)[local_20 * 0xe78] =
             (&DAT_0069df02)[(uint)(byte)(&DAT_0069eb35)[local_20 * 0xe78] * 0x20];
      }
      else {
        (&DAT_0069eb48)[local_20 * 0xe78] = (undefined1)local_8;
      }
      (&DAT_0069eb4b)[local_20 * 0xe78] = 0x10;
      (&DAT_0069eb4a)[local_20 * 0xe78] = (&DAT_0069eb4b)[local_20 * 0xe78];
      *(undefined4 *)(&DAT_0069eb4c + local_20 * 0xe78) = FUN_004f1b20((&DAT_0069eb48)[local_20 * 0xe78],(&DAT_0069eb4a)[local_20 * 0xe78]);
      local_1c[local_8] = local_1c[local_8] + 1;
    }
  }
}
