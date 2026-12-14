// MATCH: exact
// Oracle function at virtual address 0x0047c9d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0040bd30(char param_1);
int FUN_0047c8c0(int param_1);
int FUN_0047cad0(int param_1);
int FUN_0047ccf0(int param_1,int param_2,int param_3);
undefined4 FUN_004e4810(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0047c9d0(void)

{
  int local_c;
  int ff;
  int cc;
  int ss;
  int dd;
  
  local_c = 0;
  dd = 0;
  FUN_0040bd30(0x33);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b29,&DAT_006e8a00,0xff);
  ff = (int)&DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x3b3c,&DAT_006dace0,0xff);
  ss = (int)&DAT_006dace0;
  FUN_004e4810(ss,ff,0x14,0x34);
  LoadStringA(DAT_006f7348,0x3b2b,&DAT_006dace0,0xff);
  cc = (int)&DAT_006dace0;
  FUN_004039a0(cc,0xfa,0xed,4);
  FUN_0047c8c0(0);
  for (; local_c < 0x14; local_c = local_c + 1) {
    FUN_0047ccf0(local_c,0,0);
  }
  FUN_0047cad0(0);
}
