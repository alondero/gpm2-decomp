// MATCH: exact
// Oracle function at virtual address 0x004497d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_006f7348;
int FUN_004039a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined * FUN_004087b0(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044b000(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_004497d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined1 param_5,int param_6)

{
  struct {
    int cache;
    int result;
    int saved;
  } f;

  f.saved = (int)(char)DAT_006dd4f8;
  FUN_0044b000(param_3,param_4,0x6a,0xf,0x700);
  DAT_006dd4f8 = param_5;
  f.result = FUN_004417d0(param_1,param_2) - 1;
  if (f.result == -1) {
    LoadStringA(DAT_006f7348,0x125c,&DAT_006dace0,0xff);
    f.cache = (int)&DAT_006dace0;
    FUN_004039a0(f.cache,param_3,param_4,0);
  }
  else {
    FUN_004039a0((int)FUN_004087b0(f.result),param_3,param_4,0);
  }
  DAT_006dd4f8 = (undefined1)f.saved;
  if (param_6 != 0) {
    FUN_0044d6a0(param_3,param_4,0x7e,0x10);
  }
}
