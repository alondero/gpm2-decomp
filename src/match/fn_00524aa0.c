// MATCH: partial (masked 88.7%, 17 differ)
// Oracle function at virtual address 0x00524aa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_006811a0;
extern char DAT_006811a2;

int FUN_00524aa0(int param_1,int param_2)

{
  int iVar1;
  int local_18;
  int local_14;
  int local_10;
  short *local_c;
  
  iVar1 = (int)DAT_006811a0;
  local_c = (&DAT_006811a0 + 1);
  for (local_14 = 0; local_14 < iVar1; local_14 = local_14 + 1) {
    if ((*local_c == param_1) && (local_c[1] == param_2)) {
      return local_14;
    }
    local_c = local_c + 7;
  }
  local_c = (&DAT_006811a0 + 1);
  for (local_14 = 0; local_14 < iVar1; local_14 = local_14 + 1) {
    for (local_18 = -1; local_18 < 2; local_18 = local_18 + 1) {
      for (local_10 = -1; local_10 < 2; local_10 = local_10 + 1) {
        if (((int)*local_c == local_18 + param_1) && ((int)local_c[1] == local_10 + param_2)) {
          return local_14;
        }
      }
    }
    local_c = local_c + 7;
  }
  local_c = (&DAT_006811a0 + 1);
  for (local_14 = 0; local_14 < iVar1; local_14 = local_14 + 1) {
    for (local_18 = -4; local_18 < 6; local_18 = local_18 + 1) {
      for (local_10 = -4; local_10 < 6; local_10 = local_10 + 1) {
        if (((int)*local_c == local_18 + param_1) && ((int)local_c[1] == local_10 + param_2)) {
          return local_14;
        }
      }
    }
    local_c = local_c + 7;
  }
  local_c = (&DAT_006811a0 + 1);
  local_14 = 0;
  do {
    if (iVar1 <= local_14) {
      return -1;
    }
    for (local_18 = -0xe; local_18 < 0x10; local_18 = local_18 + 1) {
      for (local_10 = -0xe; local_10 < 0x10; local_10 = local_10 + 1) {
        if (((int)*local_c == local_18 + param_1) && ((int)local_c[1] == local_10 + param_2)) {
          return local_14;
        }
      }
    }
    local_c = local_c + 7;
    local_14 = local_14 + 1;
  } while( true );
}
