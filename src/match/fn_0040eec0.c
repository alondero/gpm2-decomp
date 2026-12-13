// MATCH: exact
// Oracle function at virtual address 0x0040eec0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7350;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044b000(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0040eec0(int param_1,int param_2)

{
  int iVar1;

  if (param_2 != 0) {
    FUN_0044b000((param_1 / 0xe) * 0xc3 + 0x4e,(param_1 % 0xe) * 0x14 + 0x42,0x8c,0x14,0x700);
  }
  FUN_004091c0((uint)(byte)(&DAT_006ba680)[param_1 * 2] * 2 + 1,(param_1 / 0xe) * 0xc3 + 0x1e,
               (param_1 % 0xe) * 0x14 + 0x42,0x14,0x14,DAT_006f7350);
  if (DAT_0069c994 == param_1) {
    DAT_006dd4f8 = 0xdc;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  LoadStringA(DAT_006f7348,(byte)(&DAT_006ba680)[param_1 * 2] + 0x2580,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_004039a0(iVar1,(param_1 / 0xe) * 0xc3 + 0x4e,(param_1 % 0xe) * 0x14 + 0x42,0);
  if (param_2 != 0) {
    FUN_0044d6a0((param_1 / 0xe) * 0xc3 + 0x1e,(param_1 % 0xe) * 0x14 + 0x42,0xc3,0x14);
  }
}
