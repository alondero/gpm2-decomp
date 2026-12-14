// MATCH: exact
// Oracle function at virtual address 0x00416b90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00445cf0(undefined4 param_1,int param_2,int param_3,undefined1 param_4,int param_5, char param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00416b90(int param_1,int param_2)

{
  struct {
    undefined4 local_18;
    int local_14;
    int local_10;
    int local_8;
    int xx;
  } s;
  
  s.xx = 0x41;
  s.local_10 = 0;
  s.local_14 = 0;
  if (param_2 != 0) {
    s.local_8 = 0xdc;
    s.local_18 = 0xdc;
  }
  else {
    s.local_8 = 0xdc;
    s.local_18 = 0xb;
  }
  for (; s.local_10 < param_1 + 0; s.local_10 = s.local_10 + 1) {
    if ((&DAT_0069eb3b)[s.local_10 * 0xe78] != '\x02') {
      s.xx = s.xx + 0x10;
      s.local_14 = s.local_14 + 1;
    }
  }
  FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[s.local_10 * 0xe78] * 0x14,0x14,s.xx,0,
               s.local_8);
  FUN_00445cf0(param_1,s.local_14,0,s.local_18,0xffffffe2,0);
  FUN_00445cf0(param_1,s.local_14,1,s.local_18,0xffffffe2,0);
  FUN_00445cf0(param_1,s.local_14,2,s.local_18,0xffffffe2,0);
  FUN_0044d6a0(DAT_006e8eec + 0x14,DAT_006be744 * 1 + s.xx,600,0x10);
}
