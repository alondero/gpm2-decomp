// MATCH: exact
// Oracle function at virtual address 0x004eecc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b0230;
extern unsigned short DAT_005b0b04;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_00411bf0(byte *param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int strcpy();

void FUN_004eecc0(void)

{
  int ww;

  int jj;
  int mm;
  char pp [100];
  
  mm = (uint)DAT_005b0b04;
  jj = (uint)DAT_005b0230;
  while ((mm < 0x168) && (jj < 0x6a)) {
    LoadStringA(DAT_006f7348,jj + 5000,&DAT_006dace0,0xff);
    ww = (int)&DAT_006dace0;
    strcpy(pp,ww);
    FUN_00411bf0(pp);
    FUN_0040d810(pp,0x14,mm,0xdc,0,0);
    mm = mm + 0x23;
    jj = jj + 1;
  }
  DAT_005b0b04 = DAT_005b0b04 - 4;
  if (DAT_005b0b04 < 0x28) {
    DAT_005b0b04 = DAT_005b0b04 + 0x23;
    (DAT_005b0230)++;
    if (DAT_005b0230 == 0x6a) {
      DAT_005b0b04 = 0x168;
      DAT_005b0230 = 0;
    }
  }
  FUN_0044d6a0(0,0,0x280,0x1cc);
}
