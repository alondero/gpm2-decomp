// MATCH: exact
// Oracle function at virtual address 0x004650b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00680408;
extern char DAT_0069ee9c;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e5764;
extern int DAT_006e5768;
extern int DAT_006f7348;
extern char s__d____00717af0[];
extern char s__d____00717af8[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int sprintf();

void FUN_004650b0(void)

{
  struct {
    int ww;
    int jj;
    int mm;
    int pp;
    int tt;
    int gg;
    undefined4 uVar1;
    char local_10[12];
  } s;
  
  FUN_00409ad0(0xad,0x52,0x126,0x23,0x600);
  if (DAT_00680408 == 0) {
    LoadStringA(DAT_006f7348,0x26cb,&DAT_006dace0,0xff);
    s.gg = (int)&DAT_006dace0;
    s.uVar1 = FUN_00406de0(s.gg,0x14,0x1e,0,0xdc);
  }
  else if (DAT_00680408 == 1) {
    LoadStringA(DAT_006f7348,0x2776,&DAT_006dace0,0xff);
    s.tt = (int)&DAT_006dace0;
    s.uVar1 = FUN_00406de0(s.tt,0x14,0x1e,0,0xdc);
  }
  else {
    LoadStringA(DAT_006f7348,0x2230,&DAT_006dace0,0xff);
    s.pp = (int)&DAT_006dace0;
    s.uVar1 = FUN_00406de0(s.pp,0x14,0x1e,0,0xdc);
  }
  DAT_006dd4f8 = 0xb;
  sprintf(s.local_10,s__d____00717af0,
          100 - *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78 + DAT_00680408 * 0x18));
  s.uVar1 = FUN_004039a0(s.local_10,s.uVar1,DAT_006be744 + 0x1e,0);
  DAT_006dd4f8 = -0x24;
  LoadStringA(DAT_006f7348,0x2231,&DAT_006dace0,0xff);
  s.mm = (int)&DAT_006dace0;
  s.uVar1 = FUN_004039a0(s.mm,s.uVar1,DAT_006be744 + 0x1e,0);
  LoadStringA(DAT_006f7348,0x2232,&DAT_006dace0,0xff);
  s.jj = (int)&DAT_006dace0;
  s.uVar1 = FUN_00406de0(s.jj,0x14,0x2e,0,(int)DAT_006dd4f8);
  DAT_006dd4f8 = 0xb;
  sprintf(s.local_10,s__d____00717af8,
          (int)*(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78 + DAT_00680408 * 0x18));
  s.uVar1 = FUN_004039a0(s.local_10,s.uVar1,DAT_006be744 + 0x2e,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x2233,&DAT_006dace0,0xff);
  s.ww = (int)&DAT_006dace0;
  s.uVar1 = FUN_004039a0(s.ww,s.uVar1,DAT_006be744 + 0x2e,0);
  FUN_00476150(DAT_006e5764,DAT_006e5768,0x66,0x14,
               100 - *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78 + DAT_00680408 * 0x18),100,4);
}
