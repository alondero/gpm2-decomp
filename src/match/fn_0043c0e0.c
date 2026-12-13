// MATCH: exact
// Oracle function at virtual address 0x0043c0e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0069c994[1];
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern int DAT_006b7430;
extern int DAT_006be744;
extern int DAT_006e57a4;
extern int DAT_006e57ac;
extern int DAT_006e8eec;
extern short _DAT_00716256;
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);


void FUN_0043c0e0(int param_1,int param_2)

{
  struct {
    int row;
    int color;
    byte table[8];
  } local_10;
  
  local_10.table[0] = 2;
  local_10.table[1] = 5;
  local_10.table[2] = 7;
  local_10.table[3] = 10;
  local_10.table[4] = 0xc;
  if (param_2 != 0) {
    FUN_00409ad0(DAT_006e8eec + 0x16,param_1 * 0x11 - -0x1e + DAT_006be744,0x42,0x10,0x700);
  }
  local_10.row = (&DAT_006b7430)[param_1];
  if (((int)(uint)local_10.table[_DAT_00716256] >= param_1) &&
      (param_1 >= (int)(local_10.table[_DAT_00716256] - 2))) {
    local_10.color = 100;
  }
  else {
    local_10.color = 0xb;
  }
  if (local_10.row == DAT_0069c994[0] + 0) {
    local_10.color = 0xdc;
  }
  FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[local_10.row * 0xe78] * 0x14,
               0x16,param_1 * 0x11 + 0x1e,0,local_10.color);
  FUN_00405530(DAT_006e57a4,param_1 * 0x11 + DAT_006be744 + 0x2c,DAT_006e57ac,
               param_1 * 0x11 + DAT_006be744 + 0x2c,0xe);
  if (param_2 != 0) {
    FUN_0044d6a0(DAT_006e8eec + 0x16,param_1 * 0x11 - -0x1e + DAT_006be744,0x42,0x11);
  }
}
