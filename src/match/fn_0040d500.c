// MATCH: exact
// Oracle function at virtual address 0x0040d500. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern char DAT_00715920;
extern char DAT_00715928;
extern char DAT_00715930;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411d00(void);
int sprintf();

void FUN_0040d500(void)

{
  int iVar1;
  int ff;
  int ss;

  char local_d0 [200];
  int local_8;
  
  local_8 = (int)DAT_006dd4f8;
  FUN_00411d00();
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x2522,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  sprintf(local_d0,&DAT_00715920,iVar1);
  FUN_004039a0(local_d0,10,4,7);
  LoadStringA(DAT_006f7348,0x2523,&DAT_006dace0,0xff);
  ff = (int)&DAT_006dace0;
  sprintf(local_d0,&DAT_00715928,ff);
  FUN_004039a0(local_d0,0x32,4,7);
  LoadStringA(DAT_006f7348,0x2524,&DAT_006dace0,0xff);
  ss = (int)&DAT_006dace0;
  sprintf(local_d0,&DAT_00715930,ss);
  FUN_004039a0(local_d0,0x73,4,7);
  DAT_006dd4f8 = (undefined1)local_8;
}
