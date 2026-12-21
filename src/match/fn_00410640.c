// MATCH: exact
// Oracle function at virtual address 0x00410640. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716120;
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_0040bd30(char param_1);
char * FUN_0040f7c0();
int FUN_004108b0();
int sprintf();

void FUN_00410640(void)

{
#pragma pack(push, 1)
  struct {
    int ii;
    int vv;
    int ff;
    undefined1 local_12c [12];
    undefined4 local_120;
    char local_11c [280];
  } _f;
#pragma pack(pop)
  
  _f.local_120 = 0;
  FUN_0040bd30(0x5a);
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x241b,&DAT_006dace0,0xff);
  _f.ff = (int)&DAT_006dace0;
  sprintf(_f.local_11c,_f.ff,
          &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,(int)DAT_00716120
         );
  FUN_00403d00(_f.local_11c,0x140,0x191,8);
  if (FUN_004108b0((int)DAT_006dc7e0) >= 9) {
    LoadStringA(DAT_006f7348,0x241d,&DAT_006dace0,0xff);
    _f.vv = (int)&DAT_006dace0;
    sprintf(_f.local_11c,_f.vv,
            &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14);
  }
  else {
    LoadStringA(DAT_006f7348,0x241c,&DAT_006dace0,0xff);
    _f.ii = (int)&DAT_006dace0;
    sprintf(_f.local_11c,_f.ii,
            &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,
            FUN_0040f7c0(10 - FUN_004108b0((int)DAT_006dc7e0),_f.local_12c));
  }
  FUN_00403d00(_f.local_11c,0x140,0x1b2,8);
}
