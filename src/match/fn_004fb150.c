// MATCH: exact
// Oracle function at virtual address 0x004fb150. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0058a5f8;
extern int DAT_00638ba8;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_004433b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_004fb150(int param_1)

{
  int iVar1;
  int ff;


  DAT_006dd4f8 = 0xb;
  if (*(byte *)(DAT_0058a5f8 * 0x606 - -0x517 + DAT_00638ba8) == '\x06') {
    LoadStringA(DAT_006f7348,0x3b3f,&DAT_006dace0,0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_004433b0(iVar1,0x9d,0x83,100,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x3b3e,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    FUN_004433b0(ff,0x9d,0x83,100,0);
  }
  FUN_00407de0(0x99,0x80,0x104,0x93,10,0xb,0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x99,0x82,0x69,0x10);
  }
}
