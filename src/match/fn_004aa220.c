// MATCH: partial (masked 87.2%, 94 differ)
// Oracle function at virtual address 0x004aa220. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern char DAT_006adb20;
extern short DAT_006b1ca0;
extern short DAT_006b1ca2;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1fac;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
extern char s___2d___2d___3d_00718c7c[];
extern char s___2d___2d___3d_00718c8c[];
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
undefined4 * FUN_004aad90(undefined4 *param_1);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
undefined4 FUN_004c32f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int rand();
int sprintf();


void FUN_004aa220(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined1 local_3ac [28];
  int local_390;
  int local_38c;
  int local_388;
  int local_384 [39];
  undefined4 local_2e8 [2];
  short local_2e0;
  short local_2de;
  short local_2dc;
  undefined1 local_2cc [4];
  undefined1 local_2c8;
  undefined1 local_2c7;
  short local_2c6;
  undefined1 local_2c0;
  undefined1 local_2bf;
  short local_2be;
  undefined1 local_2bc [416];
  undefined1 *local_11c;
  int local_118;
  int local_114;
  undefined4 local_110;
  undefined4 local_10c;
  char local_108 [200];
  undefined4 local_40;
  int local_3c;
  undefined4 local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined4 local_28;
  int local_24;
  short local_18;
  short local_16;
  short local_14;
  
  local_110 = 0;
  local_28 = 0x32;
  local_38 = 0x9b;
  local_40 = 0xdc;
  local_10c = 0x122;
  local_24 = 0;
  local_34 = 0;
  local_11c = local_2bc;
  local_30 = 0;
  FUN_0040bd30(0x5e);
  if (DAT_006b1fac != 0) {
    puVar2 = (undefined4 *)FUN_004aad90(local_3ac);
    puVar5 = local_2e8;
    for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar5 = *puVar2;
      puVar2 = puVar2 + 1;
      puVar5 = puVar5 + 1;
    }
    *(undefined2 *)puVar5 = *(undefined2 *)puVar2;
  }
  local_2c = 0;
  for (local_390 = 0; local_390 < DAT_006b1fac; local_390 = local_390 + 1) {
    iVar4 = FUN_004c32f0(0,(int)*(short *)(&DAT_006b1ca8 + local_390 * 0x1a),
                         (int)*(short *)(&DAT_006b1caa + local_390 * 0x1a),
                         (int)(&DAT_006b1cac)[local_390 * 0xd],0,(int)local_2e0,(int)local_2de,
                         (int)local_2dc);
    if (iVar4 != 0) {
      local_2c = local_2c + 1;
    }
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x26ce,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x32,0x32,6);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x26cf,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x32,0x46,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x26d0,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,local_28,0x78,0);
  LoadStringA(DAT_006f7348,0x26d1,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,local_38,0x78,0);
  LoadStringA(DAT_006f7348,0x26d2,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,local_40,0x78,0);
  LoadStringA(DAT_006f7348,0x26d3,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,local_10c,0x78,0);
  local_114 = (int)DAT_006b1fac;
  if (local_2c < 4) {
    for (local_390 = 0; local_390 < local_2c; local_390 = local_390 + 1) {
      local_384[local_390] = local_114 - (local_2c - local_390);
    }
  }
  else {
    for (local_390 = 0; local_390 < local_2c; local_390 = local_390 + 1) {
      local_384[local_390 + 3] = local_114 - (local_2c - local_390);
    }
    local_384[0] = local_114 + -3;
    local_384[1] = local_114 + -2;
    local_384[2] = local_114 + -1;
  }
  local_118 = 0;
  local_388 = 0x76;
  for (local_38c = 0; local_38c < local_2c; local_38c = local_38c + 1) {
    local_390 = local_384[local_38c];
    local_3c = (int)(short)(&DAT_006b1ca0)[local_390 * 0xd];
    local_118 = local_118 + 1;
    iVar4 = local_388 + 0x10;
    if ((3 < local_2c) && (local_38c == 3)) {
      DAT_006dd4f8 = 0xdc;
      local_388 = local_388 + 0x16;
      LoadStringA(DAT_006f7348,0x3b2e,&DAT_006dace0,0xff);
      FUN_004039a0(&DAT_006dace0,local_28,local_388,0);
      iVar4 = local_388 + 0x36;
    }
    local_388 = iVar4;
    if (local_118 < 0x10) {
      if ((&DAT_0069eb3b)[*(short *)(local_3c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
        DAT_006dd4f8 = 100;
        if (local_38c < 3) {
          local_24 = local_24 + 1;
          local_34 = (int)(char)(&DAT_006adb20)
                                [*(short *)(local_3c * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
        }
      }
      else {
        DAT_006dd4f8 = 0xb;
      }
      uVar3 = FUN_004087b0((int)*(short *)(local_3c * 0x606 + 0x22 + DAT_00638ba8),local_28,
                           local_388,0);
      FUN_004039a0(uVar3);
      FUN_004039a0(&DAT_0069e0f0 +
                   (uint)(byte)(&DAT_0069eb30)
                               [*(short *)(local_3c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
                   local_38,local_388,0);
      sprintf(local_108,s___2d___2d___3d_00718c7c,(int)*(short *)(&DAT_006b1ca8 + local_390 * 0x1a),
              (int)*(short *)(&DAT_006b1caa + local_390 * 0x1a),
              (int)(&DAT_006b1cac)[local_390 * 0xd]);
      FUN_004039a0(local_108,local_40,local_388,0);
      local_18 = *(short *)(&DAT_006b1ca8 + local_390 * 0x1a) - local_2e0;
      local_16 = *(short *)(&DAT_006b1caa + local_390 * 0x1a) - local_2de;
      local_14 = (&DAT_006b1cac)[local_390 * 0xd] - local_2dc;
      if (local_14 < 0) {
        local_14 = local_14 + 1000;
        local_16 = local_16 + -1;
      }
      if (local_16 < 0) {
        local_16 = local_16 + 0x3c;
        local_18 = local_18 + -1;
      }
      if (local_18 < 0) {
        LoadStringA(DAT_006f7348,0x26d4,&DAT_006dace0,0xff);
        FUN_004039a0(&DAT_006dace0,local_10c,local_388,0);
      }
      else {
        sprintf(local_108,s___2d___2d___3d_00718c8c,(int)local_18,(int)local_16,(int)local_14);
        FUN_004039a0(local_108,local_10c,local_388,0);
      }
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        *local_11c = *(undefined1 *)(local_3c * 0x606 + 0x22 + DAT_00638ba8);
        local_11c[1] = *(undefined1 *)(local_3c * 0x606 + 0x24 + DAT_00638ba8);
        local_11c[3] = DAT_006dd4f8;
        local_11c[4] = (undefined1)local_18;
        local_11c[5] = (undefined1)local_16;
        *(short *)(local_11c + 6) = local_14;
        puVar1 = local_11c + 0xc;
        local_11c = local_11c + 8;
        *puVar1 = (&DAT_006b1ca8)[local_390 * 0x1a];
        local_11c[5] = (&DAT_006b1caa)[local_390 * 0x1a];
        *(short *)(local_11c + 6) = (&DAT_006b1cac)[local_390 * 0xd];
        local_11c = local_11c + 8;
        local_30 = local_30 + 1;
      }
    }
  }
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x2670,&DAT_006dace0,0xff);
  sprintf(local_108,&DAT_006dace0,(int)local_2e0,(int)local_2de,(int)local_2dc);
  FUN_004039a0(local_108,0x32,local_388 + 0x20,0);
  LoadStringA(DAT_006f7348,0x26d5,&DAT_006dace0,0xff);
  sprintf(local_108,&DAT_006dace0,(int)_DAT_006b1ca8,(int)_DAT_006b1caa,(int)DAT_006b1cac);
  FUN_004039a0(local_108,0x32,local_388 + 0x30,0);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    local_2cc[0] = (undefined1)local_30;
    local_2c8 = (undefined1)local_2e0;
    local_2c7 = (undefined1)local_2de;
    local_2c6 = local_2dc;
    local_2c0 = DAT_006b1ca8;
    local_2bf = DAT_006b1caa;
    local_2be = DAT_006b1cac;
    FUN_00506c40(0x1c,0,0xfe,0,local_2cc,((int)local_11c - (int)local_2cc >> 3) << 3);
  }
  if (DAT_0057b2ee == 0) {
    if (local_24 < 2) {
      if (local_24 == 1) {
        FUN_004b4010(0x49,1,0x13,local_34,0,0,0);
      }
      else {
        iVar4 = rand();
        local_3c = (iVar4 * 3) / 0x7fff;
        if (local_3c == 0) {
          FUN_004b4010(0x49,1,0xe,(int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae],0,0,0);
        }
        else if (local_3c == 1) {
          if (local_2c == 0) {
            FUN_004b4010(0x49,1,0x10,0,0,0,0);
          }
          else if (local_2c == 1) {
            FUN_004b4010(0x49,1,0x12,0,0,0,0);
          }
          else {
            if (3 < local_2c) {
              local_2c = 3;
            }
            FUN_004b4010(0x49,1,0x11,local_2c,0,0,0);
          }
        }
        else if (local_3c == 2) {
          FUN_004b4010(0x49,1,0x16,(int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae],0,0,0);
        }
      }
    }
    else {
      FUN_004b4010(0x49,1,0x15,0,0,0,0);
    }
  }
}
