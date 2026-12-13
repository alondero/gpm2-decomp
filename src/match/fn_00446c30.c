// MATCH: exact
// Oracle function at virtual address 0x00446c30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069c9b0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006dfb10;
extern unsigned int DAT_006e5714;
extern unsigned int DAT_006e5718;
extern unsigned int _DAT_006dfb08;
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);


void FUN_00446c30(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6,
                 int param_7)

{
  int local_8;
  
  DAT_006e5714 = param_1;
  DAT_006e5718 = param_2;
  if (param_4 != 0) {
    _DAT_006dfb08 = 0xc;
  }
  else {
    _DAT_006dfb08 = 9;
  }
  FUN_004097f0(_DAT_006dfb08,DAT_006e5714,DAT_006e5718,0x20,0x20,&DAT_006dfb10);
  _DAT_006dfb08 = _DAT_006dfb08 + 1;
  for (local_8 = 0; local_8 + 0 < param_3; local_8 = local_8 + 1) {
    DAT_006e5714 = DAT_006e5714 + 0x20;
    FUN_004097f0(_DAT_006dfb08,DAT_006e5714,DAT_006e5718,0x20,0x20,&DAT_006dfb10);
  }
  _DAT_006dfb08 = _DAT_006dfb08 + 1;
  DAT_006e5714 = DAT_006e5714 + 0x20;
  FUN_004097f0(_DAT_006dfb08,DAT_006e5714,DAT_006e5718,0x20,0x20,&DAT_006dfb10);
  DAT_006dd4f8 = 0xb;
  FUN_00403d00(&DAT_0069c9b0 + param_6 * 0x32,(uint)(param_4 != 0) - param_3 * 0x10 + DAT_006e5714,
               (uint)(param_4 != 0) + DAT_006e5718 + 6,0);
  if (param_7 != 0) {
    FUN_0044d6a0(param_1,param_2,param_3 * 0x20 + 0x40,0x20);
  }
}
