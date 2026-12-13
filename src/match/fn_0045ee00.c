// MATCH: exact
// Oracle function at virtual address 0x0045ee00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned char DAT_006e574c;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int sprintf();

void FUN_0045ee00(unsigned int param_1,int param_2)

{
  int iVar1;
  int ff;
  int ss;
  char local_2c [40];
  
  if (param_2 != 0) {
    FUN_00409ad0(DAT_006e8eec + 0x14,param_1 * 0x12 - -0x32 + DAT_006be744,0x118,0x12,0x700);
  }
  iVar1 = *(int *)(&DAT_006e574c + (param_1 + 2) * 0x40);
  if (param_1 + 0 == DAT_0069c994) {
    DAT_006dd4f8 = -0x24;
  }
  else {
    DAT_006dd4f8 = '\v';
  }
  FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[iVar1 * 0xe78] * 0x14,0x14,
               param_1 * 0x12 + 0x32,0,(int)DAT_006dd4f8);
  if ((&DAT_0069eb3b)[iVar1 * 0xe78] == '\x02') {
    LoadStringA(DAT_006f7348,0x17a5,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    sprintf(local_2c,ff);
  }
  else {
    LoadStringA(DAT_006f7348,0x1ac4,&DAT_006dace0,0xff);
    ss = (int)&DAT_006dace0;
    sprintf(local_2c,ss,(byte)(&DAT_0069f2a6)[iVar1 * 0xe78] + 1);
  }
  FUN_00406de0(local_2c,0xeb,param_1 * 0x12 + 0x32,0,(int)DAT_006dd4f8);
  if (param_2 != 0) {
    FUN_0044d6a0(DAT_006e8eec + 0x14,param_1 * 0x12 - -0x32 + DAT_006be744,0x118,0x12);
  }
}
