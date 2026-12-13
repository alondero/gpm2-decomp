// MATCH: exact
// Oracle function at virtual address 0x004a1450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00638cf0;
extern short DAT_0066d40a;
extern short DAT_0067db2c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006dd4f8;
extern char DAT_00718a48;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_004a1580(void);
int sprintf();

void FUN_004a1450(void)

{
  int iVar1;
  char local_60 [92];
  
  iVar1 = FUN_004417d0((int)DAT_00638cf0,(int)DAT_0067db2c) + -1;
  if (DAT_0066d40a == 0) {
  }
  else {
    FUN_00427b70(0x1a,6,0x82,0xe,0xe);
    FUN_00427b70(0xa6,6,0x7f,0xe,0xb9);
    DAT_006dd4f8 = 0xdc;
    sprintf(local_60,&DAT_00718a48,FUN_004087b0(iVar1));
    FUN_004039a0(local_60,0x1c,5,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_00638cf0 * 0xe78] * 0x14,0xa8,5,0);
    FUN_004a1580();
  }
}
