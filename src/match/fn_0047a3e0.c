// MATCH: exact
// Oracle function at virtual address 0x0047a3e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0067dc07;
extern int DAT_0067dc08;
extern unsigned char DAT_00680394;
extern unsigned char DAT_00680395;
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern unsigned char DAT_00718668;
extern unsigned char DAT_0071866c;
int FUN_00407790(undefined4 param_1,undefined4 param_2);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0047a060(int param_1,int param_2,int param_3,uint param_4,int param_5);
int FUN_0047a1a0(int param_1,undefined4 param_2,undefined4 param_3);
int FUN_0047a4d0(int param_1);
int FUN_0047a5e0(void);
int FUN_0047a7f0(void);

void FUN_0047a3e0(int param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4)

{
  int local_4;

  local_4 = 0;
  DAT_0067dc07 = (undefined1)param_1;
  DAT_00680395 = (undefined1)param_2;
  DAT_00680394 = param_4;
  DAT_0067dc08 = param_3;
  FUN_0047a1a0(param_2,param_1,DAT_006f7344 + 20000);
  FUN_0044e0e0(FUN_0047a5e0,FUN_0047a7f0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_00718668,500,0x199,0,0x400d,0,0xd,0);
  FUN_0044e240(0,&DAT_0071866c,0x23a,0x199,0,0x401b,0,1,0);
  FUN_0044ead0(0);
  FUN_0047a060((int)DAT_006dc7e0,0,DAT_00680395,DAT_0067dc07,0);
  FUN_00407790(FUN_0047a4d0,3);
}
