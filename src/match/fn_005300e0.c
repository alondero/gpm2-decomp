// MATCH: partial (masked 87.3%, 46 differ)
// Oracle function at virtual address 0x005300e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069cf30;
extern short DAT_0069d23c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c784;
extern char DAT_0071c790;
extern char s__d__d_0071c788[];
extern char s_lastpit_pcx_0071c778[];
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
undefined * FUN_004087b0(int param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00519640(void);
int sprintf();

void FUN_005300e0(void)

{
  undefined4 uVar1;
  int local_a4;
  undefined *local_78;
  int local_74;
  int local_6c;
  char local_68 [100];
  
  FUN_00411d80(s_lastpit_pcx_0071c778,4);
  FUN_00519640();
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x3b14,&DAT_006dace0,0xff);
  FUN_00403d00(&DAT_006dace0,0x140,0x3f,9);
  DAT_006dd4f8 = 0xe0;
  LoadStringA(DAT_006f7348,0x3b14,&DAT_006dace0,0xff);
  FUN_00403d00(&DAT_006dace0,0x140,0x3d,9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,7,0x88,0);
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x145,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x8e,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x1cc,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0xe4,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9b,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x223,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x125,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x263,0x88,0);
  local_78 = &DAT_0069cf30;
  DAT_006dd4f8 = 0xb;
  for (local_74 = 0; local_74 < DAT_0069d23c; local_74 = local_74 + 1) {
    if (local_74 < 0xd) {
      local_6c = 7;
      local_a4 = local_74 << 4;
    }
    else {
      local_6c = 0x145;
      local_a4 = (local_74 + -0xd) * 0x10;
    }
    local_a4 = local_a4 + 0x98;
    sprintf(local_68,&DAT_0071c784,local_74 + 1);
    FUN_004039a0(local_68,local_6c,local_a4,0);
    uVar1 = FUN_004087b0((int)*(short *)(local_78 + 2),local_6c + 0x16,local_a4,0);
    FUN_004039a0(uVar1);
    FUN_004039a0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[*(short *)(local_78 + 4) * 0xe78] * 0x14,
                 local_6c + 0x87,local_a4,0);
    sprintf(local_68,s__d__d_0071c788,(int)*(short *)(local_78 + 10),(int)*(short *)(local_78 + 0xc)
           );
    FUN_004039a0(local_68,local_6c + 0xdf,local_a4,0);
    sprintf(local_68,&DAT_0071c790,(int)*(short *)(local_78 + 0xe));
    FUN_004039a0(local_68,local_6c + 0x11f,local_a4,0);
    local_78 = local_78 + 0x1a;
  }
}
