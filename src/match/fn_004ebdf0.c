// MATCH: exact
// Oracle function at virtual address 0x004ebdf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_0066dc42;
extern short DAT_0066dc50;
extern short DAT_0066dc5e;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);

void FUN_004ebdf0(void)

{
  struct {
    int ss;
    int ff;
    int vv;
    int yy;
    int x3;
    int x2;
    int x1;
  } s;
  s.x1 = 0x7e;
  s.x2 = 0x122;
  s.x3 = 0x1c2;
  FUN_0040bd30(0x49);
  DAT_006dd4f8 = 0xb;
  s.yy = 0x14f;
  LoadStringA(DAT_006f7348,0x22fa,&DAT_006dace0,0xff);
  s.vv = (int)&DAT_006dace0;
  FUN_00403d00(s.vv,s.x2,s.yy,4);
  if ((&DAT_0069eb3b)[DAT_0066dc42 * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  FUN_00403d00(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0066dc42 * 0xe78] * 0x14,s.x2,s.yy + 0x12,
               4);
  FUN_004091c0((&DAT_0069eb33)[DAT_0066dc42 * 0xe78],s.x2 - 0x36,0x18b,0x80,0x1e,DAT_006f7344);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2391,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  FUN_00403d00(s.ff,s.x1,0x173,4);
  LoadStringA(DAT_006f7348,0x2392,&DAT_006dace0,0xff);
  s.ss = (int)&DAT_006dace0;
  FUN_00403d00(s.ss,s.x3,0x182,4);
  if ((&DAT_0069eb3b)[DAT_0066dc50 * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  FUN_00403d00(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0066dc50 * 0xe78] * 0x14,s.x1,0x185,4
              );
  FUN_004091c0((&DAT_0069eb33)[DAT_0066dc50 * 0xe78],s.x1 - 0x36,0x1a9,0x80,0x1e,DAT_006f7344);
  if ((&DAT_0069eb3b)[DAT_0066dc5e * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  FUN_00403d00(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0066dc5e * 0xe78] * 0x14,s.x3,0x194,
               4);
  FUN_004091c0((&DAT_0069eb33)[DAT_0066dc5e * 0xe78],s.x3 - 0x36,0x1a9,0x80,0x1e,DAT_006f7344);
}
