// MATCH: exact
// Oracle function at virtual address 0x004097f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006b75f0;
extern unsigned char DAT_006ba800;
extern unsigned char DAT_006bd6e0;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_004112e0(void);

void FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  struct frame {
    undefined4 *local_50;
    undefined4 local_4c;
    undefined4 local_48;
    undefined4 local_44;
    undefined4 local_40;
    undefined4 local_3c;
    undefined4 local_38;
    undefined4 local_34;
    undefined4 local_30;
    undefined4 local_2c;
    undefined4 local_28;
    undefined4 local_24;
    undefined4 local_20;
    undefined4 local_1c;
    int local_18;
    int local_14;
    byte *local_10;
    byte *local_c;
    byte *local_8;
  } f;

  f.local_c = (byte *)DAT_006b75f0;
  f.local_8 = (byte *)param_6;
  f.local_10 = &DAT_006ba800;
  f.local_4c = 0;
  f.local_48 = 0;
  f.local_44 = 0x100;
  f.local_40 = 0x400;
  f.local_3c = 0x500;
  f.local_38 = 0x600;
  f.local_34 = 0x700;
  f.local_30 = 0x800;
  f.local_2c = 0x900;
  f.local_28 = 0xc00;
  f.local_24 = 0xd00;
  f.local_20 = 0xe00;
  f.local_1c = 0xf00;
  f.local_50 = &f.local_4c;
  f.local_c += param_3 * 0x280 + param_2;
  f.local_8 += param_5 * param_4 * param_1;
  if (FUN_004112e0() != 0) {
    f.local_50 = &f.local_34;
  }
  for (f.local_18 = 0; f.local_18 < param_5; f.local_18 = f.local_18 + 1) {
    for (f.local_14 = 0; f.local_14 < param_4; f.local_14 = f.local_14 + 1) {
      if ((*f.local_8 <= 6) && (*f.local_8 != 0)) {
        *f.local_10 = (&DAT_006bd6e0)[(uint)*f.local_c + f.local_50[*f.local_8]];
      }
      else {
        *f.local_10 = *f.local_8;
      }
      f.local_c = f.local_c + 1;
      f.local_8 = f.local_8 + 1;
      f.local_10 = f.local_10 + 1;
    }
    f.local_c = f.local_c + 0x280;
    f.local_c = f.local_c - param_4;
  }
  FUN_004091c0(0,param_2,param_3,param_4,param_5,&DAT_006ba800);
}
