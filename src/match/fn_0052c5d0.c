// MATCH: partial (masked 87.5%, 174 differ)
// Oracle function at virtual address 0x0052c5d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00662c80;
extern char DAT_00662c84;
extern char DAT_00662c88;
extern short DAT_0066d24e;
extern char DAT_0066dc37;
extern short DAT_0066e508;
extern char DAT_0067d9d0;
extern short DAT_0067d9d6;
extern short DAT_0067d9d8;
extern char DAT_0067d9da;
extern char DAT_00680420;
extern char DAT_00692f78;
extern char DAT_00692f80;
extern int DAT_00695f00;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb3b;
extern char DAT_006adb21;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern char DAT_006e8ef0;
extern int DAT_006f7348;
extern char DAT_0071c5f0;
extern char DAT_0071c5f4;
extern char DAT_0071c5fc;
extern char DAT_0071c600;
extern char DAT_0071c604;
extern char DAT_0071c608;
extern char DAT_0071c60c;
extern char DAT_0071c610;
extern char DAT_0071c63c;
extern char DAT_0071c640;
extern char s___1d___2d___2d___3d_0071c614[];
extern char s___1d___2d___2d___3d_0071c628[];
extern char s___2d___2d___3d_0071c644[];
extern char s__d__d_0071c5e8[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
int FUN_00407d40(int param_1,undefined4 param_2);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044ff50(int param_1);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004a0a20(int param_1);
undefined4 FUN_0051ef20(int param_1);
char * FUN_00520450(char *param_1);
int FUN_0052c400(void);
int sprintf();
int strcpy();

void FUN_0052c5d0(uint param_1,int param_2)

{

  int sVar1;
  bool bVar2;
  int iVar3;
  short iVar4;
  uint uVar5;
  undefined4 uVar6;
  int local_ac;
  int local_a0;
  int local_9c;
  int local_98;
  int mm;
  int jj;
  int ww;
  int gg;
  int tt;
  int dd;
  char local_90 [12];
  int local_84;
  int local_80;
  uint local_7c;
  int local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  undefined4 local_60;
  undefined4 local_5c;
  uint local_58;
  uint local_54;
  char local_50 [52];
  int local_1c [6];
  
  local_1c[0] = 0xf;
  local_1c[1] = 0x23;
  local_1c[2] = 0x69;
  local_1c[3] = 0xa2;
  local_1c[4] = 0xd8;
  if (((DAT_0067d9d6 != 0) && (DAT_006e8ef0 == '\v')) && (DAT_00695f00 == (void *)FUN_0052c400)) {
    local_9c = 0;
    while( true ) {
      if (1 < local_9c) break;
      sVar1 = *(short *)(&DAT_0067d9d0 + local_9c * 2);
      iVar3 = (int)sVar1;
      if (iVar3 == -1) {
      }
      else {
        DAT_00645d00 = sVar1;
        if ((sVar1 >= 0) && ((iVar4 = FUN_0051ef20((int)sVar1), iVar4 + 0) != 0)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if ((param_1 & 1) != 0) {
          local_7c = FUN_0044ff50(0x3c);
          local_84 = 0x148;
          uVar5 = -(uint)(local_9c == 0) & 0xffffff3a;
          local_80 = uVar5 + 0x1c1;
          FUN_0049d850(uVar5 + 0x1bf,0x148,0xb4,0x19);
          local_78 = *(int *)(&DAT_00692f80 + local_7c * 0x40) -
                     *(int *)(&DAT_00692f78 + local_7c * 0x40);
          if (bVar2) {
            FUN_004091c0(0,*(short *)(iVar3 * 0x606 + 0x6e + DAT_00638ba8) + local_80,local_84,5,
                         0x15,&DAT_00680420);
            FUN_004091c0(0,*(short *)(iVar3 * 0x606 + 0x70 + DAT_00638ba8) + local_80 + 0x3c,
                         local_84,5,0x15,&DAT_00680420);
            FUN_004091c0(0,*(short *)(iVar3 * 0x606 + 0x72 + DAT_00638ba8) + local_80 + 0x78,
                         local_84,5,0x15,&DAT_00680420);
          }
          if (param_2 != 0) {
            FUN_0044d6a0(local_80 + -2,local_84,0xb4,0x19);
          }
        }
        local_84 = 0x130;
        if (local_9c == 0) {
          local_80 = 0xfc;
        }
        else {
          local_80 = 0x1c2;
        }
        DAT_006dd4f8 = 0xb;
        if ((param_1 & 4) != 0) {
          local_54 = (uint)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8);
          if ((int)local_54 < 2) {
            local_54 = 1;
          }
          local_7c = (uint)*(byte *)(DAT_00645d00 * 0x606 + 0x21 + DAT_00638ba8);
          if ((int)local_54 <= (int)local_7c) {
            local_7c = local_54;
          }
          sprintf(local_50,s__d__d_0071c5e8,local_7c,
                  (int)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8));
          FUN_0049d850(local_80,local_84,0x35,0x11);
          if (bVar2) {
            FUN_00476150(local_80 + 0x15,local_84,0x20,0x11,local_7c,
                         (int)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8),0x1c);
            iVar4 = local_80 + 0x32;
            iVar3 = FUN_00407d40(local_50,0,local_84 + 3,0);
            FUN_004039a0(local_50,iVar4 - iVar3);
          }
          if (param_2 != 0) {
            FUN_0044d6a0(local_80,local_84,0x35,0x12);
          }
        }
        local_80 = local_80 + 0x3c;
        if ((param_1 & 0x10) != 0) {
          if (*(char *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8) <
              *(char *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8)) {
            *(undefined1 *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8) =
                 *(undefined1 *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8);
          }
          local_7c = (uint)*(char *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8);
          if (99 < (int)local_7c) {
            local_7c = 100;
          }
          if ((int)local_7c < 1) {
            local_7c = 0;
          }
          sprintf(local_50,&DAT_0071c5f0,local_7c);
          FUN_0049d850(local_80,local_84,0x35,0x11);
          if (bVar2) {
            FUN_00476150(local_80 + 0x16,local_84,0x1d,0x11,local_7c,
                         (int)*(char *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8),0x1c);
            iVar4 = local_80 + 0x32;
            iVar3 = FUN_00407d40(local_50,0,local_84 + 3,0);
            FUN_004039a0(local_50,iVar4 - iVar3);
          }
          if (param_2 != 0) {
            FUN_0044d6a0(local_80,local_84,0x35,0x12);
          }
        }
        local_80 = local_80 + 0x3c;
        if ((param_1 & 8) != 0) {
          local_7c = (uint)*(char *)((uint)*(byte *)(DAT_00645d00 * 0x606 + 0x511 + DAT_00638ba8) *
                                     3 + DAT_00645d00 * 0x606 + 0x519 + DAT_00638ba8);
          if ((int)local_7c >= 100) {
            local_7c = 100;
          }
          sprintf(local_50,&DAT_0071c5f4,local_7c);
          FUN_0049d850(local_80,local_84,0x35,0x11);
          if (bVar2) {
            FUN_00476150(local_80 + 0x13,local_84,0x21,0x11,local_7c,100,0x1c);
            iVar4 = local_80 + 0x32;
            iVar3 = FUN_00407d40(local_50,0,local_84 + 3,0);
            FUN_004039a0(local_50,iVar4 - iVar3);
          }
          if (param_2 != 0) {
            FUN_0044d6a0(local_80,local_84,0x35,0x12);
          }
        }
        if ((param_1 & 0x40) != 0) {
          local_84 = 0x11d;
          if (local_9c == 0) {
            local_80 = 0x196;
          }
          else {
            local_80 = 599;
          }
          DAT_006dd4f8 = 0xb;
          FUN_0049d850(local_80 + -2,0x11d,0x14,0x10);
          if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x8e) ||
             (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82)) {
            FUN_004039a0(&DAT_0071c5fc,local_80,local_84,0);
          }
          else if ((DAT_0066dc37 < 4) || ((DAT_0066e508 & 8) != 0)) {
            FUN_004039a0(&DAT_0071c600,local_80,local_84,0);
          }
          else if (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
            FUN_004039a0(&DAT_0071c604,local_80,local_84,0);
          }
          else if (((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
                   (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
                  (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
            FUN_004039a0(&DAT_0071c608,local_80,local_84,0);
          }
          else {
            local_7c = (int)*(short *)(DAT_00645d00 * 0x606 + 0xc + DAT_00638ba8) +
                       (int)DAT_0066d24e;
            if ((int)local_7c < 9) {
              FUN_004037b0(local_7c + 1,local_80 + 2,local_84,0);
            }
            else {
              FUN_004037b0(local_7c + 1,local_80,local_84,0);
            }
          }
          if (param_2 != 0) {
            FUN_0044d6a0(local_80 + -2,local_84,0x14,0x14);
          }
        }
      }
      local_9c = local_9c + 1;
    }
    if ((param_1 & 0x100) != 0) {
      DAT_006dd4f8 = 0xdc;
      local_84 = 0xf;
      local_7c = 0;
      while( true ) {
        if (4 < (int)local_7c) break;
        LoadStringA(DAT_006f7348,local_7c + 0x3ace,&DAT_006dace0,0xff);
        mm = (int)&DAT_006dace0;
        FUN_004039a0(mm,local_1c[local_7c],local_84,0);
        local_7c = local_7c + 1;
      }
      if (param_2 != 0) {
        FUN_0044d6a0(local_1c[0],local_84,200,0x10);
      }
    }
    if ((param_1 & 2) != 0) {
      FUN_0049d850(0xb,0x20,0xe6,400);
      local_7c = (uint)DAT_0067d9d8;
      local_84 = 0x1d;
      iVar3 = FUN_004a0a20(0);
      if (*(byte *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8) == '\0') {
        local_6c = (uint)(*(unsigned short *)((char *)&local_6c + 2)) << 0x10;
        local_70 = 0;
        local_74 = (uint)(ushort)local_74;
      }
      else {
        iVar4 = iVar3 * 0x438 + ((uint)*(byte *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8) * 3 + -3) * 4;
        local_74 = *(uint *)(&DAT_00662c80 + iVar4);
        local_70 = *(undefined4 *)(&DAT_00662c84 + iVar4);
        local_6c = *(int *)(&DAT_00662c88 + iVar4);
      }
      local_a0 = 0;
      while ((local_a0 < 0x1a &&
             (local_68 = FUN_004a0a20(local_7c),
             (int)*(short *)(local_68 * 0x606 + 0xc + DAT_00638ba8) == local_7c))) {
        if ((*(byte *)(local_68 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37) ||
           ((uint)*(byte *)(local_68 * 0x606 + 0x514 + DAT_00638ba8) == DAT_0066dc37 + 0x14)) {
          bVar2 = true;
        }
        else {
          bVar2 = false;
        }
        if (!bVar2) break;
        local_54 = (uint)*(short *)(local_68 * 0x606 + 0x22 + DAT_00638ba8);
        *(short *)(&DAT_0067d9da + local_a0 * 2) = (short)local_68;
        if ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[local_54 * 0xae] * 0xe78] == '\x01') {
          DAT_006dd4f8 = 0xdc;
        }
        else if (*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
          DAT_006dd4f8 = 100;
        }
        else {
          DAT_006dd4f8 = 0xb;
        }
        uVar6 = FUN_004087b0(local_54,local_1c[1],local_84,0);
        uVar6 = FUN_00520450(uVar6);
        FUN_004039a0(uVar6);
        FUN_004039a0(&DAT_0069e0f0 +
                     (uint)(byte)(&DAT_0069eb30)
                                 [*(short *)(local_68 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14
                     ,local_1c[2],local_84,0);
        sprintf(local_90,&DAT_0071c60c,(uint)*(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8));
        if (*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
          LoadStringA(DAT_006f7348,0x1c00,&DAT_006dace0,0xff);
          jj = (int)&DAT_006dace0;
          FUN_004039a0(jj,local_1c[0],local_84,0);
          LoadStringA(DAT_006f7348,0x1c01,&DAT_006dace0,0xff);
          ww = (int)&DAT_006dace0;
          FUN_004039a0(ww,local_1c[3],local_84,0);
        }
        else {
          FUN_004037b0(local_7c + 1,local_1c[0],local_84,0);
          if (*(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8) == '\0') {
            local_58 = local_58 & 0xffff0000;
            local_5c = 0;
            local_60 = local_60 & 0xffff;
          }
          else {
            iVar4 = local_68 * 0x438 +
                    ((uint)*(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8) * 3 + -3) * 4;
            local_60 = *(uint *)(&DAT_00662c80 + iVar4);
            local_5c = *(undefined4 *)(&DAT_00662c84 + iVar4);
            local_58 = *(uint *)(&DAT_00662c88 + iVar4);
          }
          if (((*(short *)(local_68 * 0x606 + 0x1a + DAT_00638ba8) < 0) &&
              (1 < *(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8))) ||
             ((*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x8d ||
              (((*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x84 ||
                (*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x86)) ||
               (*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x85)))))) {
            LoadStringA(DAT_006f7348,0x1c01,&DAT_006dace0,0xff);
            gg = (int)&DAT_006dace0;
            strcpy(local_50,gg);
            strcpy(local_90,&DAT_0071c610);
          }
          else if (*(short *)(local_68 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
            sprintf(local_50,s___1d___2d___2d___3d_0071c614,
                    (int)*(short *)(local_68 * 0x606 + 0x4ea + DAT_00638ba8),
                    (int)*(short *)(local_68 * 0x606 + 0x4ec + DAT_00638ba8),
                    (int)*(short *)(local_68 * 0x606 + 0x4ee + DAT_00638ba8),
                    (int)*(short *)(local_68 * 0x606 + 0x4f0 + DAT_00638ba8));
          }
          else if (local_7c == 0) {
            sprintf(local_50,s___1d___2d___2d___3d_0071c628,(int)(*(unsigned short *)((char *)&local_74 + 2)),(int)(short)local_70
                    ,(int)(*(short *)((char *)&local_70 + 2)),(int)(short)local_6c);
          }
          else if (*(char *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8) ==
                   *(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8)) {
            local_ac = (int)(*(short *)((char *)&local_60 + 2)) - (int)(*(short *)((char *)&local_74 + 2));
            local_98 = (int)(short)local_5c - (int)(short)local_70;
            local_1c[5] = (int)(*(short *)((char *)&local_5c + 2)) - (int)(*(short *)((char *)&local_70 + 2));
            for (local_64 = (int)(short)local_58 - (int)(short)local_6c; local_64 < 0;
                local_64 = local_64 + 1000) {
              local_1c[5] = local_1c[5] + -1;
            }
            for (; local_1c[5] < 0; local_1c[5] = local_1c[5] + 0x3c) {
              local_98 = local_98 + -1;
            }
            for (; local_98 < 0; local_98 = local_98 + 0x3c) {
              local_ac = local_ac + -1;
            }
            for (; local_ac < 0; local_ac = local_ac + 1) {
            }
            if (local_98 < 0x33) {
              FUN_004039a0(&DAT_0071c640,local_1c[3] + -5,local_84,0);
              sprintf(local_50,s___2d___2d___3d_0071c644,local_98,local_1c[5],local_64);
            }
            else {
              LoadStringA(DAT_006f7348,0x1c01,&DAT_006dace0,0xff);
              tt = (int)&DAT_006dace0;
              strcpy(local_50,tt);
              strcpy(local_90,&DAT_0071c63c);
            }
          }
          else {
            LoadStringA(DAT_006f7348,0x3adc,&DAT_006dace0,0xff);
            dd = (int)&DAT_006dace0;
            sprintf(local_50,dd,
                    (uint)*(byte *)(iVar3 * 0x606 + 0x21 + DAT_00638ba8) -
                    (uint)*(byte *)(local_68 * 0x606 + 0x21 + DAT_00638ba8));
          }
          FUN_004039a0(local_50,local_1c[3],local_84,0);
          FUN_004039a0(local_90,local_1c[4] + 4,local_84,0);
        }
        local_a0 = local_a0 + 1;
        local_7c = local_7c + 1;
        local_84 = local_84 + 0xf;
      }
      if (param_2 != 0) {
        FUN_0044d6a0(0xb,0x20,0xe8,400);
      }
    }
  }
}
