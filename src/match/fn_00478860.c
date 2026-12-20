// MATCH: partial (masked 99.9%, 0 differ)
// Oracle function at virtual address 0x00478860. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern int DAT_0069c998;
extern unsigned char DAT_0069f050;
extern char DAT_0069f05a;
extern char DAT_0069f0c6;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411bf0(byte *param_1);
int FUN_00475ec0(int param_1,int param_2,byte param_3);
int FUN_00476390(int param_1,int param_2);
int sprintf();
int strcpy();

void FUN_00478860(void)

{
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
  } s;
  int iVar1;
  int local_e8;
  uint local_e4;
  uint local_e0;
  int local_dc;
  int local_d8;
  char local_d0 [200];
  uint local_8;
  
  FUN_0040bd30(0x14);
  strcpy(local_d0,(&PTR_s_Active_Suspension_0071e6f8)[DAT_0069c998]);
  FUN_00411bf0(local_d0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x17ed,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  local_d8 = FUN_004039a0(s.slot0,0x28,0x32,4) + 10;
  FUN_004039a0(local_d0,local_d8,0x32,6);
  DAT_006dd4f8 = 0xdc;
  if ((&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] == 'd') {
    LoadStringA(DAT_006f7348,0x26c5,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    sprintf(local_d0,s.slot1);
  }
  else {
    LoadStringA(DAT_006f7348,0x26c2,&DAT_006dace0,0xff);
    s.slot2 = &DAT_006dace0;
    sprintf(local_d0,s.slot2,
            (byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] / 10 + 1);
  }
  FUN_004039a0(local_d0,0x28,0x52,0);
  LoadStringA(DAT_006f7348,0x26c7,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_004039a0(s.slot3,0x82,0xe1,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x26c3,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_004039a0(s.slot4,0x82,0x6e,0);
  for (local_e8 = 0; local_e8 < 3; local_e8 = local_e8 + 1) {
    FUN_00475ec0(DAT_0069c998,local_e8,0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,local_e8 + 0x26bf,&DAT_006dace0,0xff);
    s.slot5 = &DAT_006dace0;
    FUN_004039a0(s.slot5,0x28,local_e8 * 0x14 + 0x82,0);
    if ((&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] == 'd') {
      LoadStringA(DAT_006f7348,0x23a5,&DAT_006dace0,0xff);
      s.slot6 = &DAT_006dace0;
      FUN_00403d00(s.slot6,0xb4,local_e8 * 0x14 + 0x83,0);
    }
  }
  local_d8 = 0x82;
  local_dc = 0xf2;
  for (local_e8 = 0; local_e8 < 3; local_e8 = local_e8 + 1, local_dc = local_dc + 0x14) {
    local_d8 = 0x82;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,local_e8 + 0x26bf,&DAT_006dace0,0xff);
    s.slot7 = &DAT_006dace0;
    FUN_004039a0(s.slot7,0x28,local_dc + 2,0);
    local_8 = ((uint *)(&DAT_0069f0c6 + DAT_0069c998 * 0xc + DAT_006dc7e0 * 0xe78))[local_e8];
    iVar1 = ((int *)(&DAT_0069f05a +
                     DAT_0069c998 * 0xc + DAT_006dc7e0 * 0xe78))[local_e8];
    if (local_8 == 0) {
      local_e4 = 0;
    }
    else {
      local_e4 = (uint)(iVar1 * 100) / local_8;
    }
    local_e4 = local_e4 >= 100 ? 100 : local_e4;
    if (local_e4 == 0) {
      LoadStringA(DAT_006f7348,0x26c8,&DAT_006dace0,0xff);
      s.slot8 = &DAT_006dace0;
      FUN_004039a0(s.slot8,0x82,local_dc + 2,0);
    }
    else if (local_e4 <= 0) {
      LoadStringA(DAT_006f7348,0x26c9,&DAT_006dace0,0xff);
      s.slot9 = &DAT_006dace0;
      FUN_004039a0(s.slot9,0x82,local_dc + 2,0);
    }
    else {
      local_e4 = local_e4 / 10;
    }
    for (local_e0 = 0; (int)local_e0 < ((int)local_e4 + 0); local_e0 = local_e0 + 1) {
      if ((local_e0 & 1) != 0) {
        FUN_004091c0(local_e8 + 1,local_d8,local_dc,0x14,0x14,DAT_006e8ed0);
        local_d8 = local_d8 + 0x14;
      }
      else {
        FUN_004091c0(local_e8 + 4,local_d8,local_dc,0x14,0x14,DAT_006e8ed0);
      }
    }
  }
  FUN_00476390(0,0);
  FUN_00476390(1,0);
  FUN_00476390(2,0);
}
