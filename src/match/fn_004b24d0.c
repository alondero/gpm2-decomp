// MATCH: exact
// Oracle function at virtual address 0x004b24d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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


int FUN_004b24d0(int param_1,int param_2)

{
  int local_c;
  int local_8;
  
  local_8 = 0;
  if (*(short *)(param_2 + 0x2a) != *(short *)(param_1 + 0x2a)) {
    local_8 = local_8 + 0x19;
  }
  else {
    for (local_c = 0; local_c < *(short *)(param_2 + 0x2a); local_c = local_c + 1) {
      if (*(short *)(param_2 + 0x1c + local_c * 2) != *(short *)(param_1 + 0x1c + local_c * 2)) {
        local_8 = local_8 + 1;
      }
    }
  }
  if (*(short *)(param_2 + 0x16) != *(short *)(param_1 + 0x16)) {
    local_8 = local_8 + ((int)*(short *)(param_2 + 0x18) - (int)*(short *)(param_1 + 0x18));
  }
  if (*(short *)(param_2 + 0x18) != *(short *)(param_1 + 0x18)) {
    local_8 = local_8 + ((int)*(short *)(param_2 + 0x18) - (int)*(short *)(param_1 + 0x18));
  }
  if (*(short *)(param_2 + 0x2c) != *(short *)(param_1 + 0x2c)) {
    local_8 = local_8 + 5;
  }
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    if (*(byte *)(local_c + 0x89 + param_2) != *(byte *)(local_c + 0x89 + param_1)) {
      local_8 = local_8 + 10;
    }
  }
  if (*(short *)(param_2 + 0x72) != *(short *)(param_1 + 0x72)) {
    local_8 = local_8 + 5;
  }
  if (*(short *)(param_2 + 0x76) != *(short *)(param_1 + 0x76)) {
    local_8 = local_8 + 5;
  }
  return local_8;
}
