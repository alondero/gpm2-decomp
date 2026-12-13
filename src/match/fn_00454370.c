// MATCH: exact
// Oracle function at virtual address 0x00454370. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern short DAT_00645d02;
extern char DAT_006b4780;
extern int DAT_00680404;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007177d0;
extern char DAT_007177d4;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_00458b00(int param_1,int param_2);
int sprintf();

void FUN_00454370(uint param_1)

{
  int iVar1;

  int local_34;
  char local_30 [40];
  int local_8;
  
  local_8 = FUN_004417d0(DAT_0069c994,DAT_0069c998);
  local_34 = 0xb8;
  DAT_00680404 = DAT_0069c998;
  FUN_00458b00(4,4);
  if (DAT_00645d02 == 5) {
    local_34 = local_34 - 0x20;
  }
  DAT_006dd4f8 = 0xb;
  sprintf(local_30,&DAT_007177d0,(&DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) + 0x6a);
  local_34 = FUN_004039a0(local_30,local_34,0x1b1,0);
  DAT_006dd4f8 = 100;
  if (local_8 == 0) {
    LoadStringA(DAT_006f7348,0x19e8,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
    sprintf(local_30,iVar1);
  }
  else {
    sprintf(local_30,&DAT_007177d4,FUN_004087b0(local_8 + -1));
  }
  FUN_004039a0(local_30,local_34,0x1b1,0);
  FUN_0044eb90(4,param_1 < 1 ? 4 : 0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x2d,0x1b1,0x9b,0x10);
  }
}
