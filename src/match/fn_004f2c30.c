// MATCH: exact
// Oracle function at virtual address 0x004f2c30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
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

extern int DAT_0069c998;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd500;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined * FUN_004a6370(undefined4 param_1);
undefined4 FUN_004f2d30(int param_1,int param_2);
int atoi();
int sprintf();

void FUN_004f2c30(int param_1)

{
  struct {
    int hidden;
    char buffer[232];
    int value;
  } local_f0;
  
  if (param_1 != 0) {
    FUN_00409ad0(DAT_006e8eec + 0x12,DAT_006be744 + 0xab,0xc3,0x10,0x700);
  }
  local_f0.value = FUN_004f2d30(DAT_0069c998,atoi(&(&DAT_006dd500)[200]));
  LoadStringA(DAT_006f7348,0x3aa7,&DAT_006dace0,0xff);
  local_f0.hidden = (int)&DAT_006dace0;
  sprintf(local_f0.buffer,local_f0.hidden,FUN_004a6370(local_f0.value));
  FUN_00406de0(local_f0.buffer,0x12,0xab,0,0xdc);
  if (param_1 != 0) {
    FUN_0044d6a0(DAT_006e8eec + 0x12,DAT_006be744 + 0xab,0xc3,0x10);
  }
}
