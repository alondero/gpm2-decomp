// MATCH: exact
// Oracle function at virtual address 0x0043bff0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006f7348;
extern short _DAT_00716256;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00411340(int param_1);
int FUN_0043c0e0(int param_1,int param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);
int sprintf();


void FUN_0043bff0(void)

{
  int iVar1;
  int cc;
  int local_134;
  char local_130 [300];
  
  local_134 = 0;
  FUN_00411340(0);
  FUN_0044ad40(2,0xe,1);
  LoadStringA((&DAT_006f7348)[0],(int)_DAT_00716256 + 0x1cbb,&DAT_006e8a00,0xff);
  iVar1 = (int)&DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x1ac6,&DAT_006dace0,0xff);
  cc = (int)&DAT_006dace0;
  sprintf(local_130,cc,iVar1);
  FUN_00406de0(local_130,0x14,0x10e,0,0xdc);
  for (; local_134 < 0xd; local_134 = local_134 + 1) {
    FUN_0043c0e0(local_134,0);
  }
}
