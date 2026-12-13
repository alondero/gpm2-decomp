// MATCH: exact
// Oracle function at virtual address 0x00455db0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7378;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_00455db0(int param_1)

{
  struct {
    int vv;
    int ff;
    int local_c;
    int yy;
  } s;
  
  s.local_c = 0;
  if (param_1 != 0) {
    FUN_0049d850(99,0x66,0x73,0x41);
  }
  FUN_004091c0(0,0x62,0x6f,5,0x2c,DAT_006f7378 + 0x7c10);
  for (; s.local_c < *(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) + -1;
      s.local_c = s.local_c + 1) {
    s.yy = *(short *)(&DAT_006b479c +
                      DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0 + s.local_c * 2) + 100;
    FUN_004091c0(0,s.yy,0x6f,5,0x2c,DAT_006f7378 + 0x7c10);
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x19f6,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  FUN_004039a0(s.ff,0x12,0x67,0);
  LoadStringA(DAT_006f7348,0x1a08,&DAT_006dace0,0xff);
  s.vv = (int)&DAT_006dace0;
  FUN_004039a0(s.vv,0x12,0x77,0);
  if (param_1 != 0) {
    FUN_0044d6a0(99,0x66,0x73,0x41);
  }
}
