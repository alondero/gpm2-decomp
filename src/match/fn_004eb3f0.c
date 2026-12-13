// MATCH: exact
// Oracle function at virtual address 0x004eb3f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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

extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned short DAT_0066dc40;
extern short DAT_0066dc42;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_00411bf0(byte *param_1);
int FUN_00412760(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
char * FUN_00520450(char *param_1);
int strcpy();

void FUN_004eb3f0(void)

{
  struct {
    int ff;
    int ss;
    int local_50;
    undefined4 name;
    int width;
    int iVar1;
    int local_40;
    char local_3c[52];
    int local_8;
  } s;
  
  s.local_40 = DAT_005b0b04;
  s.local_50 = (uint)DAT_005b0ae0;
  FUN_00412760();
  strcpy(s.local_3c,&DAT_005b0af0);
  FUN_00411bf0(s.local_3c);
  for (; s.local_40 < 0x168 && s.local_50 < 0x1a;) {
    s.local_8 = (int)(short)(&DAT_0066dc40)[s.local_50 * 7];
    s.iVar1 = (int)(short)(&DAT_0066dc42)[s.local_50 * 7];
    if ((&DAT_0066dc42)[s.local_50 * 7] != -1) {
      s.name = FUN_00520450(FUN_004087b0(s.local_8));
      FUN_004091c0(s.local_50,0x32,s.local_40 + -3,0x21,0x21,DAT_00713cf0);
      FUN_004091c0((&DAT_0069eb33)[s.iVar1 * 0xe78],0x1c2 - s.local_40,s.local_40,0x80,0x1e,DAT_006f7344);
      if ((&DAT_0069eb3b)[s.iVar1 * 0xe78] == '') {
        FUN_0040d810(s.name,0x82,s.local_40,0xe0,0,0);
      }
      else {
        FUN_0040d810(s.name,0x82,s.local_40,0xdc,0,0);
      }
      FUN_0040d810(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[s.iVar1 * 0xe78] * 0x14,0x186,s.local_40,
                   0xe0,0,0);
    }
    s.local_40 = s.local_40 + 0x23;
    s.local_50 = s.local_50 + 1;
  }
  DAT_005b0b04 = DAT_005b0b04 + -4;
  if (DAT_005b0b04 < 0x28) {
    DAT_005b0b04 = DAT_005b0b04 + 0x23;
    DAT_005b0ae0++;

    if (DAT_005b0ae0 == 0x1a) {
      DAT_005b0b04 = 0x168;
      DAT_005b0ae0 = 0;
    }
  }
  FUN_0049d850(0x32,0x1e,0x244,0x28);
  FUN_0049d850(0x32,0x168,0x244,0x1a);
  if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
    FUN_0044eb90(1,0x40);
  }
  else {
    FUN_0044eb90(1,0);
  }
  LoadStringA(DAT_006f7348,0x7d2,&DAT_006dace0,0xff);
  s.ss = (int)&DAT_006dace0;
  s.width = FUN_0040d810(s.ss,0x15,0x1b,10,0,0);
  FUN_0040d810(s.local_3c,s.width,0x1b,10,0,0);
  LoadStringA(DAT_006f7348,0x7d2,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  s.width = FUN_0040d810(s.ff,0x13,0x19,0xdc,0,0);
  FUN_0040d810(s.local_3c,s.width,0x19,0xe0,0,0);
  FUN_0044d6a0(0x13,0x19,0x24e,0x1e);
  FUN_0044d6a0(0x32,0x3c,0x24e,300);

}
