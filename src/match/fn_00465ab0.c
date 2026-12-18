// MATCH: partial (masked 78.4%, 427 differ)
// Oracle function at virtual address 0x00465ab0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef sprintf
#undef strcat
#undef strchr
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

extern unsigned short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern unsigned char DAT_0069def2;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_0069f051;
extern unsigned char DAT_0069f052;
extern unsigned char DAT_0069f053;
extern unsigned char DAT_0069f054;
extern unsigned char DAT_0069f055;
extern unsigned char DAT_0069f056;
extern unsigned char DAT_0069f057;
extern unsigned char DAT_0069f058;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_0069f16d;
extern unsigned char DAT_0069f62a;
extern unsigned char DAT_0069f62c;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b2254;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006dace0;
extern unsigned short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned char DAT_00715f80;
extern unsigned char DAT_00717b30;
extern unsigned char DAT_00717b34;
extern unsigned char DAT_00717b38;
extern unsigned char *PTR_DAT_0071d39c;
extern unsigned char *PTR_s_Active_Suspension_0071d37c;
extern unsigned char *PTR_s_Advanced_Steering_0071d388;
extern unsigned char *PTR_s_Advanced_Suspension_0071d398;
extern unsigned char *PTR_s_Air_Box_0071d360;
extern unsigned char *PTR_s_Brake_System_0071d340;
extern unsigned char *PTR_s_E_M_S__0071d348;
extern unsigned char *PTR_s_Electrical_System_0071d330;
extern unsigned char *PTR_s_Front_Wing_0071d364;
extern unsigned char *PTR_s_Fully_Automatic_Gears_0071d394;
extern unsigned char *PTR_s_Nose_Cone_0071d378;
extern unsigned char *PTR_s_Rear_Wing_0071d368;
extern unsigned char *PTR_s_Semi_Automatic_Gears_0071d390;
extern unsigned char *PTR_s_Side_Pods_0071d35c;
extern unsigned char *PTR_s_Skirt_0071d38c;
extern unsigned char *PTR_s_Steering_System_0071d34c;
extern unsigned char *PTR_s_Suspension_0071d33c;
extern unsigned char *PTR_s_Traction_Control_0071d380;
extern unsigned char *PTR_s_Transmission_0071d344;
extern unsigned char *PTR_s_Turbo_0071d384;
extern unsigned char *PTR_s_Vanes_0071d374;
int FUN_004039a0();
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00407d40();
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(undefined4 param_1);
int FUN_004417d0(uint param_1,uint param_2);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
int FUN_0045c0a0(int param_1);
int FUN_004654a0(void);
int FUN_00467c90(int param_1,int param_2,int param_3,int param_4,undefined4 param_5, undefined4 param_6,int param_7,int param_8,int param_9,int param_10);
undefined4 FUN_0049d120(int param_1,int param_2);
bool FUN_0049d1f0(int param_1,int param_2,int param_3);
bool FUN_0049d290(int param_1,int param_2);
undefined4 FUN_004ce400(undefined4 param_1,undefined4 param_2,int param_3);
undefined4 FUN_00511610();
int memset();
int qsort();
int sprintf();
int strcat();
int strchr();
int strcpy();

void FUN_00465ab0(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char *_Format;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined *puVar8;
  undefined1 *puVar9;
  int local_808;
  int local_804;
  size_t local_800;
  int local_7fc;
  int local_7f8;
  uint local_7f4;
  byte local_7f0 [2];
  int local_7ee;
  byte local_7ea;
  int local_7e8;
  byte local_7e4;
  uint local_74c [120];
  int local_56c;
  undefined *local_568;
  undefined4 local_564;
  int local_560;
  int local_55c;
  char *local_558;
  int local_554;
  uint local_550;
  char local_54c [100];
  undefined1 local_4e8 [100];
  undefined1 local_484 [100];
  undefined1 local_420 [500];
  int local_22c;
  int local_228;
  undefined *local_224;
  int local_220;
  int local_21c [6];
  char local_204 [500];
  int local_10;
  undefined4 local_c;
  int local_8;
  
  local_22c = 0xaa;
  local_21c[4] = 400;
  local_554 = 0x6e;
  local_228 = 0x10;
  local_21c[0] = 0xc;
  local_21c[1] = 0xb;
  local_21c[2] = 1;
  local_21c[3] = 0x11;
  FUN_0045c0a0(0);
  memset(local_74c,0,0x1e0);
  for (local_7f8 = 0; local_7f8 < 0x28; local_7f8 = local_7f8 + 1) {
    local_74c[local_7f8 * 3 + 1] = 0x7fff;
  }
  local_224 = &DAT_006b4780 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90;
  for (local_7fc = 0; local_7fc < 0xd; local_7fc = local_7fc + 1) {
    if ((&DAT_0069eb3b)[local_7fc * 0xe78] != '\x02') {
      for (local_808 = 0; local_808 < 3; local_808 = local_808 + 1) {
        local_568 = &DAT_006b4780 + local_7fc * 0x1b0 + local_808 * 0x90;
        for (local_800 = 0; (int)local_800 < 0x13; local_800 = local_800 + 1) {
          FUN_0045b630(local_7fc,local_808,local_800,0,&local_550);
          if ((int)local_74c[local_800 * 3] < (int)local_550) {
            local_74c[local_800 * 3] = local_550;
          }
          if ((int)local_550 < (int)local_74c[local_800 * 3 + 1]) {
            local_74c[local_800 * 3 + 1] = local_550;
          }
        }
        for (local_800 = 0; (int)local_800 < 9; local_800 = local_800 + 1) {
          local_550 = (uint)(byte)(&DAT_0069f050)[local_7fc * 0xe78 + local_800];
          if ((int)local_74c[local_800 * 3 + 0x39] < (int)local_550) {
            local_74c[local_800 * 3 + 0x39] = local_550;
          }
          if ((int)local_550 < (int)local_74c[local_800 * 3 + 0x3a]) {
            local_74c[local_800 * 3 + 0x3a] = local_550;
          }
        }
        if ((int)local_74c[0x5d] < (int)*(short *)(local_568 + 0x80)) {
          local_74c[0x5d] = (int)*(short *)(local_568 + 0x80);
        }
        if ((int)*(short *)(local_568 + 0x80) < (int)local_74c[0x5e]) {
          local_74c[0x5e] = (int)*(short *)(local_568 + 0x80);
        }
        if ((int)local_74c[0x5a] < (int)*(short *)(local_568 + 0x82)) {
          local_74c[0x5a] = (int)*(short *)(local_568 + 0x82);
        }
        if ((int)*(short *)(local_568 + 0x82) < (int)local_74c[0x5b]) {
          local_74c[0x5b] = (int)*(short *)(local_568 + 0x82);
        }
        if ((int)local_74c[0x60] < (int)*(short *)(local_568 + 0x7c)) {
          local_74c[0x60] = (int)*(short *)(local_568 + 0x7c);
        }
        if ((int)*(short *)(local_568 + 0x7c) < (int)local_74c[0x61]) {
          local_74c[0x61] = (int)*(short *)(local_568 + 0x7c);
        }
        if ((int)local_74c[0x66] < (int)*(short *)(local_568 + 0x7e)) {
          local_74c[0x66] = (int)*(short *)(local_568 + 0x7e);
        }
        if ((int)*(short *)(local_568 + 0x7e) < (int)local_74c[0x67]) {
          local_74c[0x67] = (int)*(short *)(local_568 + 0x7e);
        }
        if ((int)local_74c[99] <
            (int)*(short *)(&DAT_0069def2 + (uint)(byte)(&DAT_0069eb35)[local_7fc * 0xe78] * 0x20))
        {
          local_74c[99] =
               (int)*(short *)(&DAT_0069def2 + (uint)(byte)(&DAT_0069eb35)[local_7fc * 0xe78] * 0x20
                              );
        }
        if ((int)*(short *)(&DAT_0069def2 + (uint)(byte)(&DAT_0069eb35)[local_7fc * 0xe78] * 0x20) <
            (int)local_74c[100]) {
          local_74c[100] =
               (int)*(short *)(&DAT_0069def2 + (uint)(byte)(&DAT_0069eb35)[local_7fc * 0xe78] * 0x20
                              );
        }
      }
    }
  }
  FUN_0040bd30(0x5b);
  FUN_004654a0();
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x264e,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x1e,0x4a,4);
  if (DAT_00645d02 == 7) {
    iVar1 = FUN_004417d0(DAT_0069c994,DAT_0069c998);
    iVar1 = iVar1 + -1;
    if (iVar1 == -1) {
      LoadStringA(DAT_006f7348,0x19e8,&DAT_006dace0,0xff);
      LoadStringA(DAT_006f7348,0x19e8,&DAT_006dace0,0xff);
      iVar1 = FUN_00407d40(&DAT_006dace0,0,0x2d,0);
      FUN_004039a0(&DAT_006dace0,0x212 - iVar1);
    }
    else {
      FUN_00414540(iVar1);
      FUN_004091c0(0,0x21f,0x20,0x40,0x40,DAT_00713cf0);
      DAT_006dd4f8 = 0xb;
      uVar2 = FUN_004087b0(iVar1,0,0x2d,0);
      iVar3 = FUN_00407d40(uVar2);
      uVar2 = FUN_004087b0(iVar1,0x212 - iVar3);
      FUN_004039a0(uVar2);
    }
  }
  DAT_006dd4f8 = 0xdc;
  local_55c = 0;
  do {
    if (5 < local_55c) {
      return;
    }
    local_204[0] = '\0';
    local_10 = 0;
    switch(local_55c) {
    case 0:
      local_56c = (int)*(short *)(local_224 + 0x82);
      local_21c[5] = local_74c[0x5a];
      local_8 = 0;
      if ((int)*(short *)(&DAT_0069def2 + (uint)(byte)(&DAT_0069eb35)[DAT_0069c994 * 0xe78] * 0x20)
          != local_74c[99]) {
        LoadStringA(DAT_006f7348,0x265a,&DAT_006dace0,0xff);
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,&DAT_006dace0);
      }
      if (((DAT_0069cefc & 4) == 0) &&
         ((byte)(&DAT_0069f052)[DAT_0069c994 * 0xe78] != local_74c[0x3f])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Turbo_0071d384);
      }
      if ((byte)local_224[5] != local_74c[0xf]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Transmission_0071d344);
      }
      if ((byte)local_224[6] != local_74c[0x12]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_E_M_S__0071d348);
      }
      if (3 < local_10) {
        local_10 = 3;
      }
      if (local_10 == 0) {
        LoadStringA(DAT_006f7348,0x2658,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
        local_56c = local_21c[5];
      }
      else {
        LoadStringA(DAT_006f7348,local_10 + 0x264f,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0,local_54c,local_4e8,local_484,local_420);
      }
      iVar1 = FUN_0049d1f0(DAT_0069c994,DAT_0069c998,
                           (int)*(short *)(&DAT_0069def2 +
                                          (uint)(byte)(&DAT_0069eb35)[DAT_0069c994 * 0xe78] * 0x20))
      ;
      if (iVar1 == 0) {
        strcat(local_204,&DAT_00717b30);
        LoadStringA(DAT_006f7348,0x2657,&DAT_006dace0,0xff);
        pcVar5 = &DAT_006dace0;
        pcVar4 = strchr(local_204,0);
        strcat(pcVar4,pcVar5);
      }
      iVar1 = FUN_0049d290(DAT_0069c994,DAT_0069c998);
      if (iVar1 == 0) {
        strcat(local_204,&DAT_00717b34);
        LoadStringA(DAT_006f7348,0x265b,&DAT_006dace0,0xff);
        pcVar5 = &DAT_006dace0;
        pcVar4 = strchr(local_204,0);
        strcat(pcVar4,pcVar5);
        for (local_804 = 0; local_804 < 4; local_804 = local_804 + 1) {
          iVar1 = local_21c[local_804];
          iVar3 = FUN_004ce400(DAT_0069c994,DAT_0069c998,iVar1);
          if ((iVar3 != 0) &&
             (FUN_0045b630(DAT_0069c994,DAT_0069c998,iVar1,0,&local_560),
             (byte)(&DAT_0069f16d)[iVar1 * 0x10 + local_560 + DAT_006dc7e0 * 0xe78] < 0x10)) {
            LoadStringA(DAT_006f7348,0x265e,&DAT_006dace0,0xff);
            puVar8 = (&PTR_s_Electrical_System_0071d330)[iVar1];
            pcVar5 = &DAT_006dace0;
            pcVar4 = strchr(local_204,0);
            sprintf(pcVar4,pcVar5,puVar8);
            local_804 = 100;
          }
        }
        if (local_804 < 100) {
          for (local_804 = 0; local_804 < 4; local_804 = local_804 + 1) {
            iVar1 = local_21c[local_804];
            if ((uint)*(byte *)((uint)(byte)(&DAT_00715f80)[iVar1] + DAT_006dc7e0 * 0xe78 + 0x69f16b
                               + iVar1 * 0x10) != (byte)(&DAT_00715f80)[iVar1] - 1) {
              LoadStringA(DAT_006f7348,0x265f,&DAT_006dace0,0xff);
              puVar8 = (&PTR_s_Electrical_System_0071d330)[iVar1];
              pcVar5 = &DAT_006dace0;
              pcVar4 = strchr(local_204,0);
              sprintf(pcVar4,pcVar5,puVar8);
              local_804 = 100;
            }
          }
        }
      }
      break;
    case 1:
      local_56c = (int)*(short *)(local_224 + 0x80);
      local_21c[5] = local_74c[0x5d];
      local_8 = 0;
      if (((DAT_0069cefc & 4) == 0) &&
         ((byte)(&DAT_0069f052)[DAT_0069c994 * 0xe78] != local_74c[0x3f])) {
        local_10 = 1;
        strcpy(local_54c,PTR_s_Turbo_0071d384);
      }
      if (((DAT_0069cefc & 0x40) == 0) &&
         ((byte)(&DAT_0069f056)[DAT_0069c994 * 0xe78] != local_74c[0x4b])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Fully_Automatic_Gears_0071d394);
      }
      if (((DAT_0069cefc & 0x20) == 0) &&
         ((byte)(&DAT_0069f055)[DAT_0069c994 * 0xe78] != local_74c[0x48])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Semi_Automatic_Gears_0071d390);
      }
      if ((byte)local_224[6] != local_74c[0x12]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_E_M_S__0071d348);
      }
      if (local_10 == 0) {
        LoadStringA(DAT_006f7348,0x2659,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
        local_56c = local_21c[5];
      }
      else {
        if (3 < local_10) {
          local_10 = 3;
        }
        LoadStringA(DAT_006f7348,local_10 + 0x264f,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0,local_54c,local_4e8,local_484,local_420);
      }
      break;
    case 2:
      local_56c = (local_74c[0x67] + local_74c[0x66]) - (int)*(short *)(local_224 + 0x7e);
      local_21c[5] = local_74c[0x66];
      local_8 = local_74c[0x67];
      local_10 = 0;
      if (*(short *)(local_224 + 0x7a) < (short)(ushort)DAT_006adb1e) {
        LoadStringA(DAT_006f7348,0x265d,&DAT_006dace0,0xff);
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,&DAT_006dace0);
      }
      if ((byte)local_224[0xe] != local_74c[0x2a]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Rear_Wing_0071d368);
      }
      if ((byte)local_224[0xd] != local_74c[0x27]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Front_Wing_0071d364);
      }
      if ((byte)local_224[0xb] != local_74c[0x21]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Side_Pods_0071d35c);
      }
      if (((DAT_0069cefc & 0x10) == 0) &&
         ((byte)(&DAT_0069f054)[DAT_0069c994 * 0xe78] != local_74c[0x45])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Skirt_0071d38c);
      }
      if ((byte)local_224[0x11] != local_74c[0x33]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Vanes_0071d374);
      }
      if ((byte)local_224[0xc] != local_74c[0x24]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Air_Box_0071d360);
      }
      if ((byte)local_224[0x12] != local_74c[0x36]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Nose_Cone_0071d378);
      }
      if (local_10 == 0) {
        LoadStringA(DAT_006f7348,0x2660,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
        local_56c = local_21c[5];
      }
      else {
        if (3 < local_10) {
          local_10 = 3;
        }
        LoadStringA(DAT_006f7348,local_10 + 0x264f,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0,local_54c,local_4e8,local_484,local_420);
      }
      break;
    case 3:
      local_56c = (local_74c[0x60] + local_74c[0x61]) - (int)*(short *)(local_224 + 0x7c);
      local_21c[5] = local_74c[0x60];
      local_8 = local_74c[0x61];
      if (((DAT_0069cefc & 0x100) == 0) &&
         ((byte)(&DAT_0069f058)[DAT_0069c994 * 0xe78] != local_74c[0x51])) {
        local_10 = 1;
        strcpy(local_54c,PTR_DAT_0071d39c);
      }
      if (((DAT_0069cefc & 0x80) == 0) &&
         ((byte)(&DAT_0069f057)[DAT_0069c994 * 0xe78] != local_74c[0x4e])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Advanced_Suspension_0071d398);
      }
      if (((DAT_0069cefc & 8) == 0) &&
         ((byte)(&DAT_0069f053)[DAT_0069c994 * 0xe78] != local_74c[0x42])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Advanced_Steering_0071d388);
      }
      if (((DAT_0069cefc & 1) == 0) &&
         ((byte)(&DAT_0069f050)[DAT_0069c994 * 0xe78] != local_74c[0x39])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Active_Suspension_0071d37c);
      }
      iVar1 = FUN_0049d120(DAT_0069c994,DAT_0069c998);
      if (iVar1 != 0) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_E_M_S__0071d348);
      }
      if ((byte)local_224[4] != local_74c[0xc]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Brake_System_0071d340);
      }
      if ((byte)local_224[3] != local_74c[9]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Suspension_0071d33c);
      }
      if ((byte)local_224[8] != local_74c[0x15]) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Steering_System_0071d34c);
      }
      if (((DAT_0069cefc & 2) == 0) &&
         ((byte)(&DAT_0069f051)[DAT_0069c994 * 0xe78] != local_74c[0x3c])) {
        iVar1 = local_10 * 100;
        local_10 = local_10 + 1;
        strcpy(local_54c + iVar1,PTR_s_Traction_Control_0071d380);
      }
      if (local_10 == 0) {
        LoadStringA(DAT_006f7348,0x265c,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
        local_56c = local_21c[5];
      }
      else {
        if (3 < local_10) {
          local_10 = 3;
        }
        do {
          LoadStringA(DAT_006f7348,local_10 + 0x264f,&DAT_006dace0,0xff);
          sprintf(local_204,&DAT_006dace0,local_54c,local_4e8,local_484,local_420);
          local_10 = local_10 + -1;
          iVar1 = FUN_00407d40(local_204,0);
        } while (0x1ae < iVar1);
      }
      for (local_7f8 = 0; local_7f8 < 0x13; local_7f8 = local_7f8 + 1) {
        if ((local_224[local_7f8 + 0x56] == '\0') &&
           (iVar1 = FUN_004ce400(local_7fc,local_808,local_7f8), iVar1 != 0)) {
          LoadStringA(DAT_006f7348,0x2709,&DAT_006dace0,0xff);
          sprintf(local_204,&DAT_006dace0,(&PTR_s_Electrical_System_0071d330)[local_7f8]);
          break;
        }
      }
      if (*(ushort *)(&DAT_0069f62a + DAT_0069c994 * 0xe78) < 300) {
        LoadStringA(DAT_006f7348,10000,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
      }
      if (*(ushort *)(&DAT_0069f62c + DAT_0069c994 * 0xe78) < 100) {
        LoadStringA(DAT_006f7348,10000,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
      }
      break;
    case 4:
      local_564 = 0;
      local_c = 0x7fff;
      local_56c = 0;
      local_8 = 0;
      local_800 = 0;
      local_21c[5] = 0;
      for (local_7f8 = 0; local_7f8 < 0x13; local_7f8 = local_7f8 + 1) {
        iVar1 = FUN_004ce400(DAT_0069c994,DAT_0069c998,local_7f8);
        if (iVar1 != 0) {
          local_21c[5] = local_21c[5] + 100;
          local_56c = local_56c + *(short *)(local_224 + local_7f8 * 2 + 0x2e);
          *(int *)(local_7f0 + local_800 * 6 + -4) =
               (int)*(short *)(local_224 + local_7f8 * 2 + 0x2e);
          local_7f0[local_800 * 6] = (byte)local_7f8;
          local_800 = local_800 + 1;
        }
      }
      qsort(&local_7f4,local_800,6,(void *)FUN_00511610);
      if (local_7f4 == 100) {
        LoadStringA(DAT_006f7348,0x264b,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
      }
      else if (local_7f4 < 0x5a) {
        if (local_7f4 == 0) {
          LoadStringA(DAT_006f7348,0x264c,&DAT_006dace0,0xff);
          sprintf(local_204,&DAT_006dace0,(&PTR_s_Electrical_System_0071d330)[local_7f0[0]]);
        }
        else {
          LoadStringA(DAT_006f7348,0x264d,&DAT_006dace0,0xff);
          sprintf(local_204,&DAT_006dace0,(&PTR_s_Electrical_System_0071d330)[local_7f0[0]],
                  (int)*(short *)(local_224 + (uint)local_7f0[0] * 2 + 0x2e),
                  (&PTR_s_Electrical_System_0071d330)[local_7ea],
                  (int)*(short *)(local_224 + (uint)local_7ea * 2 + 0x2e),
                  (&PTR_s_Electrical_System_0071d330)[local_7e4],
                  (int)*(short *)(local_224 + (uint)local_7e4 * 2 + 0x2e));
          iVar1 = FUN_00407d40(local_204,0);
          if ((0x1ae < iVar1) || (local_7e8 == 100)) {
            LoadStringA(DAT_006f7348,0x2653,&DAT_006dace0,0xff);
            sprintf(local_204,&DAT_006dace0,(&PTR_s_Electrical_System_0071d330)[local_7f0[0]],
                    (int)*(short *)(local_224 + (uint)local_7f0[0] * 2 + 0x2e),
                    (&PTR_s_Electrical_System_0071d330)[local_7ea],
                    (int)*(short *)(local_224 + (uint)local_7ea * 2 + 0x2e));
            iVar1 = FUN_00407d40(local_204,0);
            if ((0x1ae < iVar1) || (local_7ee == 100)) {
              LoadStringA(DAT_006f7348,0x26fe,&DAT_006dace0,0xff);
              sprintf(local_204,&DAT_006dace0,(&PTR_s_Electrical_System_0071d330)[local_7f0[0]],
                      (int)*(short *)(local_224 + (uint)local_7f0[0] * 2 + 0x2e));
            }
          }
        }
      }
      else {
        LoadStringA(DAT_006f7348,0x3b88,&DAT_006dace0,0xff);
        strcpy(local_204,&DAT_006dace0);
      }
      break;
    case 5:
      local_56c = (int)*(short *)(local_224 + 0x74);
      local_21c[5] = (int)DAT_0069cefa;
      local_8 = 0;
      if (local_56c < local_21c[5]) {
        LoadStringA(DAT_006f7348,0x2648,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0,local_21c[5] - local_56c);
      }
      else if (local_21c[5] == local_56c) {
        LoadStringA(DAT_006f7348,0x2649,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0);
      }
      else {
        LoadStringA(DAT_006f7348,0x264a,&DAT_006dace0,0xff);
        sprintf(local_204,&DAT_006dace0,local_56c - local_21c[5]);
        strcat(local_204,&DAT_00717b38);
        local_800 = 0;
        while (((int)local_800 < 0x13 && (local_10 < 3))) {
          iVar1 = FUN_004ce400(DAT_0069c994,DAT_0069c998,local_800);
          if (iVar1 != 0) {
            FUN_0045b630(DAT_0069c994,DAT_0069c998,local_800,0,&local_560);
            for (local_7f8 = 0xf; -1 < local_7f8; local_7f8 = local_7f8 + -1) {
              if (((byte)(&DAT_0069f16c)[local_800 * 0x10 + DAT_006dc7e0 * 0xe78 + local_7f8] <
                   (byte)(&DAT_00715f80)[local_800]) &&
                 (*(short *)(&DAT_006b2254 + (local_800 * 0x10 + local_7f8) * 6) <
                  *(short *)(&DAT_006b2254 + (local_800 * 0x10 + local_560) * 6))) {
                iVar1 = local_10 * 100;
                local_10 = local_10 + 1;
                strcpy(local_54c + iVar1,(&PTR_s_Electrical_System_0071d330)[local_800]);
                local_7f8 = 0;
              }
            }
          }
          local_800 = local_800 + 1;
        }
        if (3 < local_10) {
          local_10 = 3;
        }
        if (local_10 != 0) {
          LoadStringA(DAT_006f7348,local_10 + 0x2661,&DAT_006dace0,0xff);
          puVar9 = local_420;
          puVar7 = local_484;
          puVar6 = local_4e8;
          pcVar4 = local_54c;
          _Format = &DAT_006dace0;
          pcVar5 = strchr(local_204,0);
          sprintf(pcVar5,_Format,pcVar4,puVar6,puVar7,puVar9);
        }
      }
      local_21c[5] = local_21c[5] << 1;
    }
    local_220 = local_554;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,local_55c + 0x25f8,&DAT_006dace0,0xff);
    FUN_004039a0(&DAT_006dace0,0x1e,local_554 + 2,0);
    if (local_55c == 5) {
      FUN_00467c90(local_22c,local_554,local_21c[4],local_228,0xdc,0x19,local_8,local_56c,
                   local_21c[5],0);
      FUN_00405530((local_21c[4] >> 1) + local_22c,local_554 + -2,(local_21c[4] >> 1) + local_22c,
                   local_228 + local_554 + 2,10);
    }
    else {
      FUN_00467c90(local_22c,local_554,local_21c[4],local_228,0x5b,0xe0,local_8,local_56c,
                   local_21c[5],0);
    }
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(local_204,local_22c,local_554 + 0x13,0);
    local_558 = local_204;
    while (local_558 = strchr(local_558,0x7e), local_558 != (char *)0x0) {
      local_554 = local_554 + 0x10;
      local_558 = local_558 + 1;
    }
    iVar1 = local_554 + 0x23;
    local_554 = local_554 + 0x28;
    FUN_00407de0(0x19,local_220 + -5,0x262,iVar1,10,10,0);
    FUN_00405530(local_22c + -5,local_220 + -5,local_22c + -5,local_554 + -5,10);
    local_55c = local_55c + 1;
  } while( true );
}
