// MATCH: partial (masked 84.3%, 76 differ)
// Oracle function at virtual address 0x004f1110. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069c874;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069df02;
extern char DAT_0069e890;
extern char DAT_0069eb3b;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_0069eb4b;
extern char DAT_0069eb4c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e8b10;
extern char DAT_006e8b2e;
extern char DAT_006e8b30;
extern int DAT_006f7348;
extern char DAT_0071b2b8;
extern char DAT_0071b2bc;
extern char DAT_0071b2c0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3);
int FUN_004f16f0(int param_1);
int sprintf();

void FUN_004f1110(void)

{
  int iVar1;
  int local_64;
  int local_60;
  uint local_5c;
  int local_58;
  char local_4c [68];
  int local_8;
  
  local_5c = 0;
  FUN_0040bd30(0x26);
  FUN_00429f90();
  LoadStringA(DAT_006f7348,0x3af6,&DAT_006dace0,0xff);
  iVar1 = FUN_00406de0(&DAT_006dace0,0x1e,0x35,4,0xb);
  LoadStringA(DAT_006f7348,0x1a32,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,iVar1 + 10,0x35,6,0xb);
  LoadStringA(DAT_006f7348,0x1a2d,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0xe4,0x43,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a2e,&DAT_006dace0,0xff);
  sprintf(local_4c,&DAT_006dace0,(uint)DAT_0069c874);
  FUN_00406de0(local_4c,0x140,0x43,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a2f,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x18b,0x43,0,0xdc);
  LoadStringA(DAT_006f7348,0x1a30,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x18b,0x4f,0,0xdc);
  LoadStringA(DAT_006f7348,0x22f3,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x1d2,0x43,0,0xdc);
  LoadStringA(DAT_006f7348,0x22f4,&DAT_006dace0,0xff);
  FUN_00406de0(&DAT_006dace0,0x1d2,0x4f,0,0xdc);
  local_58 = 0x5c;
  for (; (int)local_5c < 5; local_5c = local_5c + 1) {
    if ((byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == local_5c) {
      DAT_006dd4f8 = 'd';
    }
    else {
      DAT_006dd4f8 = '\v';
    }
    FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006e8b2e + local_5c * 0x24)],0xe4,local_58,0,
                 DAT_006dd4f8);
    if ((byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == local_5c) {
      sprintf(local_4c,&DAT_0071b2b8,*(undefined4 *)(&DAT_0069eb4c + DAT_006dc7e0 * 0xe78));
    }
    else {
      sprintf(local_4c,&DAT_0071b2bc,*(undefined4 *)(&DAT_006e8b30 + local_5c * 0x24));
    }
    FUN_004039a0(local_4c,0x14f,local_58,(int)DAT_006dd4f8);
    local_8 = 0;
    for (local_60 = 0; local_60 < 0xd; local_60 = local_60 + 1) {
      if (((&DAT_0069eb3b)[local_60 * 0xe78] != '\x02') &&
         ((byte)(&DAT_0069eb48)[local_60 * 0xe78] == local_5c)) {
        local_8 = local_8 + 1;
      }
    }
    iVar1 = FUN_004f16f0((int)DAT_006dc7e0);
    sprintf(local_4c,&DAT_0071b2c0,local_8);
    FUN_00406de0(local_4c,0x195,local_58,0,(int)DAT_006dd4f8);
    if ((iVar1 < 0x10) && ((int)(char)(&DAT_0069df02)[iVar1 * 0x20] == local_5c)) {
      FUN_004039a0(&DAT_0069e890 + (char)(&DAT_0069def0)[iVar1 * 0x20] * 0x14,0x1d2,local_58,0);
    }
    else {
      for (local_64 = 0;
          ((int)(char)(&DAT_0069df02)[local_64 * 0x20] != local_5c && (local_64 < 0x10));
          local_64 = local_64 + 1) {
      }
      if (local_64 < 0x10) {
        FUN_004039a0(&DAT_0069e890 + (char)(&DAT_0069def0)[local_64 * 0x20] * 0x14,0x1d2,local_58,0)
        ;
      }
      else {
        LoadStringA(DAT_006f7348,0x22f5,&DAT_006dace0,0xff);
        FUN_004039a0(&DAT_006dace0,0x1d2,local_58,0);
      }
    }
    local_58 = local_58 + 0x26;
  }
  if ((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == '\x05') {
    FUN_004f05b0(0xffffffff,0,0);
  }
  else {
    FUN_004f05b0((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78],
                 &DAT_006e8b10 + (uint)(byte)(&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] * 0x24,
                 (&DAT_0069eb4b)[DAT_006dc7e0 * 0xe78]);
  }
}
