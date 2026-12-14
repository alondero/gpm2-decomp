// MATCH: exact
// Oracle function at virtual address 0x0047d350. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_0069eb24;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_007181f0;
extern unsigned char DAT_00718480;

uint FUN_0047d350(int param_1,int param_2,int param_3)

{
  uint local_4c;
  int local_48 [17];
  
  local_48[0] = 0x8c;
  local_48[1] = 0x87;
  local_48[2] = 0x82;
  local_48[3] = 0x7d;
  local_48[4] = 0x78;
  local_48[5] = 0x73;
  local_48[6] = 0x6e;
  local_48[7] = 0x69;
  local_48[8] = 100;
  local_48[9] = 100;
  local_48[10] = 100;
  local_48[0xb] = 0x5f;
  local_48[0xc] = 0x5f;
  local_48[0xd] = 0x5a;
  local_48[0xe] = 0x5a;
  local_48[0xf] = 0x5a;
  local_48[0x10] = 0x5a;
  local_4c = *(int *)(&DAT_007181f0 + param_2 * 4) * param_3 * 1000;
  if (5 < DAT_0069eb24) {
    if (((&DAT_00718480)[param_2] & 8) != 0) {
      local_4c = local_48[0x10 - (uint)(byte)(&DAT_0069f2a6)[param_1 * 0xe78]] * local_4c;
    }
    else {
      local_4c = local_48[(byte)(&DAT_0069f2a6)[param_1 * 0xe78]] * local_4c;
    }
    local_4c = local_4c / 100;
  }
  return local_4c;
}
