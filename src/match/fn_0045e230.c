// MATCH: exact
// Oracle function at virtual address 0x0045e230. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_00680f7c;
extern unsigned int DAT_00680f80;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004433b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_0045e230(unsigned char param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar1;
  char local_2c [40];
  
  if (param_1 != '\0') {
    FUN_0049d850(0x50,0x5a,0xdc,0x46);
  }
  FUN_00476150(0x50,0x5d,0x96,0x14,DAT_00680f80,0xeb,0xc);
  FUN_00476150(0x50,0x79,0x96,0x14,DAT_00680f7c,0xeb,0xc);
  DAT_006dd4f8 = 0xb;
  uVar1 = DAT_00680f80;
  LoadStringA(DAT_006f7348,0x1a94,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  sprintf(local_2c,iVar1,uVar1);
  FUN_004433b0(local_2c,0xec,0x62,0x28,0);
  uVar1 = DAT_00680f7c;
  LoadStringA(DAT_006f7348,0x1a94,&DAT_006dace0,0xff);
  iVar2 = (int)&DAT_006dace0;
  sprintf(local_2c,iVar2,uVar1);
  FUN_004433b0(local_2c,0xec,0x7e,0x28,0);
  if (param_1 != '\0') {
    FUN_0044d6a0(0x50,0x5a,0xdc,0x46);
  }
}
