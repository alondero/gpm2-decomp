// MATCH: partial (masked 99.8%, 1 differ)
// Oracle function at virtual address 0x004d04d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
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

extern char DAT_0069def0;
extern char DAT_0069def6;
extern char DAT_0069e890;
extern char DAT_0069eb35;
extern char DAT_0069eb66;
extern char DAT_0069eb6c;
extern char DAT_0069f4ec;
extern unsigned char DAT_006adb1e;
extern short DAT_00716120;
extern char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern char DAT_00719a04;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
char * FUN_00477ad0(char *param_1,char *param_2);
undefined * FUN_004a6370(undefined4 param_1);
int FUN_004cff40(int param_1,int param_2);
int FUN_004d0030(undefined4 param_1,int param_2);
int sprintf();
int strcat();
int strcpy();

void FUN_004d04d0(void)

{
  undefined1 local_pad[12];

  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
    char *slot4;
    char *slot5;
    char *slot6;
    char *slot7;
    char *slot8;
    char *slot9;
    char *slot10;
  } s;
  int iVar1;
  int iVar2;
  int local_1ec;
  uint local_1e8;
  int local_1d8;
  char local_1cc [452];
  uint local_8;
  int local_x;
  int local_w;
  
  local_x = 0x26;
  local_1d8 = 0x50;
  local_w = (int)DAT_00716120;
  local_1e8 = (uint)DAT_006adb1e;
  local_8 = 0;
  FUN_0040bd30(0x51);
  for (local_1ec = 0; local_1ec < 4; local_1ec = local_1ec + 1) {
    if (local_8 < *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78)) {
      local_8 = local_8 + FUN_004cff40((int)DAT_006dc7e0,local_1ec);
    }
  }
  iVar2 = 0;
  for (local_1ec = 0; local_1ec < 3; local_1ec = local_1ec + 1) {
    if (*(short *)(&DAT_006b47fa + local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0) < (int)local_1e8) {
      iVar2 = iVar2 + 1;
    }
  }
  if (local_8 == 0) {
    local_1d8 = 0;
  }
  else {
    local_1d8 = (int)(*(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78) / local_8);
  }
  local_1d8 = min(iVar2,local_1d8);
  DAT_006dd4f8 = 0xb;
  if (*(int *)(&DAT_0069def6 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20) == 0) {
    LoadStringA(DAT_006f7348,0x26e7,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    FUN_004039a0(s.slot0,0x24,0x3f,4);
  }
  else {
    LoadStringA(DAT_006f7348,0x26e6,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    FUN_004039a0(s.slot1,0x24,0x3f,4);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x270a,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  sprintf(local_1cc,s.slot2);
  FUN_004039a0(local_1cc,local_x,0x52,0);
  local_1d8 = 0x8f;
  for (local_1ec = 0; local_1ec < 3; local_1ec = local_1ec + 1) {
    DAT_006dd4f8 = 0xb;
    if ((((int)*(short *)(&DAT_006b47fa + local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0) < (int)local_1e8)
        && ((byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] >= 100)) ||
       (*(short *)(&DAT_006b47fa + local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0) == -1)) {
      DAT_006dd4f8 = 0xe0;
    }
    if (*(short *)(&DAT_006b47fa + local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0) >= 0) {
      LoadStringA(DAT_006f7348,0x26ea,&DAT_006dace0,0xff);
      s.slot4 = &DAT_006dace0;
      sprintf(local_1cc,s.slot4,
              *(short *)(&DAT_006b47fa + local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0) + 0x7cc);
    }
    else {
      LoadStringA(DAT_006f7348,0x26ec,&DAT_006dace0,0xff);
      s.slot3 = &DAT_006dace0;
      strcpy(local_1cc,s.slot3);
    }
    FUN_004039a0(local_1cc,0xaa,local_1d8 + 5,0);
    DAT_006dd4f8 = 0xb;
    if ((&DAT_006b4808)[local_1ec * 0x90 + DAT_006dc7e0 * 0x1b0] != '\0') {
      FUN_00477ad0(&DAT_0069e890 +
                   (&DAT_0069def0)[(uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20] *
                   0x14,local_1cc);
      strcat(local_1cc,&DAT_00719a04);
      LoadStringA(DAT_006f7348,6000,&DAT_006dace0,0xff);
      s.slot6 = &DAT_006dace0;
      strcat(local_1cc,s.slot6);
    }
    else {
      LoadStringA(DAT_006f7348,0x26eb,&DAT_006dace0,0xff);
      s.slot5 = &DAT_006dace0;
      strcpy(local_1cc,s.slot5);
      DAT_006dd4f8 = 0xe0;
    }
    FUN_004039a0(local_1cc,0xaa,local_1d8 + 0x26,0);
    FUN_004091c0(0,0x28,local_1d8 + 10,0x80,0x1e,DAT_006f7344);
    local_1d8 = local_1d8 + 0x48;
  }
  if ((byte)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] >= 100) {
    iVar1 = local_1e8;
  }
  else {
    local_1e8 = *(ushort *)(&DAT_0069eb66 + DAT_006dc7e0 * 0xe78) - 0x7cc;
  }
  DAT_006dd4f8 = 100;
  local_1d8 = 0x15e;
  LoadStringA(DAT_006f7348,0x26f7,&DAT_006dace0,0xff);
  s.slot7 = &DAT_006dace0;
  local_x = FUN_004039a0(s.slot7,0x28,local_1d8,0) + 5;
  iVar1 = FUN_004d0030((int)DAT_006dc7e0,1);
  LoadStringA(DAT_006f7348,0x26f4,&DAT_006dace0,0xff);
  s.slot8 = &DAT_006dace0;
  sprintf(local_1cc,s.slot8,local_1e8 + 0x7cc,FUN_004a6370(iVar1));
  FUN_004039a0(local_1cc,local_x,local_1d8,0);
  iVar1 = *(int *)(&DAT_0069def6 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x20);
  if (iVar1 == 0) {
    LoadStringA(DAT_006f7348,0x26f6,&DAT_006dace0,0xff);
    s.slot9 = &DAT_006dace0;
    sprintf(local_1cc,s.slot9);
  }
  else {
    LoadStringA(DAT_006f7348,0x26f5,&DAT_006dace0,0xff);
    s.slot10 = &DAT_006dace0;
    sprintf(local_1cc,s.slot10,FUN_004a6370(iVar1));
  }
  FUN_004039a0(local_1cc,local_x,local_1d8 + 0x10,0);
}
