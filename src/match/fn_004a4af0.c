// MATCH: exact
// Oracle function at virtual address 0x004a4af0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00695f00;
extern unsigned char DAT_006b4756;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004a42c0(void);

void FUN_004a4af0(int param_1)

{
  struct {
    char *slot2;
    char *slot1;
    char *slot0;
  } gg;
  int mm;
  int pp;
  int ww;
  int jj;
  
  mm = 0xd7;
  pp = mm;
  ww = 0;
  if (DAT_00695f00 != (void *)FUN_004a42c0) goto end;
  if (param_1 != 0) {
    FUN_0049d850(0x23,pp,0x82,100);
    FUN_0049d850(0x23,pp,300,0x20);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x3b4e,&DAT_006dace0,0xff);
  gg.slot0 = &DAT_006dace0;
  FUN_004039a0(gg.slot0,0x23,mm,0);
  mm = mm + 0x14;
  DAT_006dd4f8 = 0xb;
  for (jj = 0; jj < 5; jj = jj + 1) {
    if (((1 << jj) & (uint)DAT_006b4756) != 0) {
      LoadStringA(DAT_006f7348,jj + 0x262,&DAT_006dace0,0xff);
      gg.slot1 = &DAT_006dace0;
      FUN_004039a0(gg.slot1,0x3c,mm,0);
      mm = mm + 0x10;
      ww = ww + 1;
    }
  }
  if (ww == 0) {
    LoadStringA(DAT_006f7348,0x3b4f,&DAT_006dace0,0xff);
    gg.slot2 = &DAT_006dace0;
    FUN_004039a0(gg.slot2,0x3c,mm,0);
  }
  if (param_1 != 0) {
    FUN_0044d6a0(0x23,pp,0x82,100);
    FUN_0044d6a0(0x23,pp,300,0x20);
  }
end:;
}
