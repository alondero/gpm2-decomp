// MATCH: partial (masked 89.1%, 114 differ)
// Oracle function at virtual address 0x00482880. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_00651b80;
extern unsigned char DAT_00661100;
extern short DAT_0066d1ac;
extern short DAT_0066d24e;
extern short DAT_0066d266;
extern unsigned char DAT_0066d3b2;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_00680420;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern int DAT_00695f00;
extern char DAT_006dd4f8;
extern char DAT_006e8ef0;
extern char DAT_00718840;
extern char DAT_0071884c;
extern char DAT_00718850;
extern char DAT_00718858;
extern char DAT_0071885c;
extern char DAT_00718860;
extern char DAT_00718864;
extern char s__d__d_00718844[];
int FUN_004037b0();
int FUN_004039a0();
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_0044d6a0(int a1, int a2, int a3, int a4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044ff50(int param_1);
int FUN_00451620(int param_1,int param_2);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_00481250();
int FUN_0049d850(int p1,int row,int width,int height);
int FUN_0051ef20(int car);
int FUN_00520f60(int pp,int mm,int jj);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00482880(uint param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int local_d8;
  char local_cc [200];
  
  bVar2 = false;
  if ((DAT_00645d00 >= 0) && ((iVar3 = FUN_0051ef20((int)DAT_00645d00), iVar3 + 0) != 0)) {
    bVar2 = true;
  }
  if (((DAT_0066d40a != 0) && (DAT_006e8ef0 == '\v')) && (DAT_00695f00 == (void *)FUN_00481250)) {
    DAT_006dd4f8 = 0xb;
    if ((((param_1 & 2) != 0) && ((iVar3 = FUN_0044ff50(6), iVar3 + 0) != -1)) && (DAT_00645d00 != -1)) {
      iVar1 = *(int *)(&DAT_00692f78 + iVar3 * 0x40);
      iVar5 = *(int *)(&DAT_00692f74 + iVar3 * 0x40);
      FUN_0049d850(iVar5,iVar1 + 7,0x91,0x10);
      uVar4 = FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8),iVar5 + 4,
                           iVar1 + 9,0);
      uVar4 = FUN_004039a0(uVar4);
      uVar4 = FUN_004039a0(&DAT_00718840,uVar4,iVar1 + 9,0);
      DAT_006dd4f8 = 0xdc;
      uVar4 = FUN_00527180((int)DAT_00645d00,uVar4,iVar1 + 9,0);
      FUN_004037b0(uVar4);
      DAT_006dd4f8 = 0xb;
      if ((DAT_0066e508 & 0x10) != 0) {
        if (*(byte *)(DAT_00645d00 * 0x606 + 0x26 + DAT_00638ba8) == '\0') {
          FUN_00407de0(*(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0x16,iVar1 + 10,
                       *(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0xc,iVar1 + 0x14,0xe0,0xe0,0);
        }
        else if (*(byte *)(DAT_00645d00 * 0x606 + 0x26 + DAT_00638ba8) == '\x01') {
          FUN_00407de0(*(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0x16,iVar1 + 10,
                       *(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0xc,iVar1 + 0x14,0xdc,0xdc,0);
        }
        else {
          FUN_00407de0(*(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0x16,iVar1 + 10,
                       *(int *)(&DAT_00692f7c + iVar3 * 0x40) + -0xc,iVar1 + 0x14,0xb,0xb,0);
        }
      }
      if (param_2 != 0) {
        FUN_0044d6a0(iVar5,iVar1 + 7,0xb1,0x13);
      }
    }
    if ((((param_1 & 1) != 0) && ((iVar3 = FUN_0044ff50(0x26), iVar3 + 0) != -1)) && (DAT_00645d00 != -1))
    {
      iVar1 = *(int *)(&DAT_00692f78 + iVar3 * 0x40);
      iVar5 = *(int *)(&DAT_00692f74 + iVar3 * 0x40);
      FUN_0049d850(iVar5 + -4,iVar1,0xb4,0x1c);
      if (bVar2) {
        FUN_004091c0(0,(int)*(short *)(DAT_00645d00 * 0x606 + 0x6e + DAT_00638ba8) +
                       *(int *)(&DAT_00692f74 + iVar3 * 0x40),iVar1 + 4,5,0x15,&DAT_00680420);
        FUN_004091c0(0,(int)*(short *)(DAT_00645d00 * 0x606 + 0x70 + DAT_00638ba8) +
                       *(int *)(&DAT_00692f74 + (iVar3 + 1) * 0x40),iVar1 + 4,5,0x15,&DAT_00680420);
        FUN_004091c0(0,(int)*(short *)(DAT_00645d00 * 0x606 + 0x72 + DAT_00638ba8) +
                       *(int *)(&DAT_00692f74 + (iVar3 + 2) * 0x40),iVar1 + 4,5,0x15,&DAT_00680420);
      }
      if (param_2 != 0) {
        FUN_0044d6a0(iVar5 + -4,iVar1,0xb4,0x1c);
      }
    }
    if (((param_1 & 0x20) != 0) && ((iVar3 = FUN_0044ff50(7), iVar3 + 0) != -1)) {
      FUN_0049d850(*(undefined4 *)(&DAT_00692f74 + iVar3 * 0x40),
                   *(int *)(&DAT_00692f78 + iVar3 * 0x40) + 1,0x3a,0x1a);
      FUN_004091c0(0,*(int *)(&DAT_00692f74 + iVar3 * 0x40) + (uint)DAT_00661100 + -5,
                   *(int *)(&DAT_00692f78 + iVar3 * 0x40) + 5,5,0x15,&DAT_00680420);
      if (param_2 != 0) {
        FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + iVar3 * 0x40),
                     *(int *)(&DAT_00692f78 + iVar3 * 0x40) + 1,0x3a,0x1a);
      }
    }
    if (((param_1 & 0x80) != 0) && ((iVar3 = FUN_0044ff50(0x37), iVar3 + 0) != -1)) {
      for (local_d8 = 0; local_d8 < 4; local_d8 = local_d8 + 1) {
        if (((DAT_00645d00 == -1) ||
            (*(byte *)(DAT_00645d00 * 0x606 + local_d8 + 0x5e + DAT_00638ba8) == -1)) || (!bVar2)) {
          FUN_00451620(iVar3 + local_d8,0);
        }
        else {
          FUN_0044eb90(iVar3 + local_d8,4);
        }
      }
      if (param_2 != 0) {
        FUN_0044d6a0(0x1a6,0x195,0xa0,0x14);
      }
    }
    if ((((param_1 & 4) != 0) && ((iVar3 = FUN_0044ff50(0x26), iVar3 + 0) != -1)) && (DAT_00645d00 != -1))
    {
      iVar1 = *(int *)(&DAT_00692f74 + iVar3 * 0x40);
      iVar3 = *(int *)(&DAT_00692f78 + iVar3 * 0x40);
      iVar5 = iVar3 + -0x16;
      uVar6 = (uint)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8);
      if ((int)uVar6 < 2) {
        uVar6 = 1;
      }
      uVar7 = (uint)*(byte *)(DAT_00645d00 * 0x606 + 0x21 + DAT_00638ba8);
      if ((int)uVar6 <= (int)uVar7) {
        uVar7 = uVar6;
      }
      sprintf(local_cc,s__d__d_00718844,uVar7,
              (int)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8));
      FUN_0049d850(iVar1,iVar5,0x3c,0x11);
      if (bVar2) {
        FUN_00476150(iVar1 + 0x19,iVar5,0x1c,0x11,uVar7,uVar6,0x1c);
        iVar3 = FUN_00407d40(local_cc,0,iVar3 + -0x13,0);
        FUN_004039a0(local_cc,(iVar1 + 0x35) - iVar3);
      }
      if (param_2 != 0) {
        FUN_0044d6a0(iVar1,iVar5,0x3c,0x1e);
      }
    }
    if ((((param_1 & 0x10) != 0) && (iVar3 = FUN_0044ff50(0x27), iVar3 != -1)) &&
       (DAT_00645d00 != -1)) {
      iVar1 = *(int *)(&DAT_00692f74 + iVar3 * 0x40);
      iVar3 = *(int *)(&DAT_00692f78 + iVar3 * 0x40);
      iVar5 = iVar3 + -0x16;
      if (*(char *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8) <
          *(char *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8)) {
        *(undefined1 *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8) =
             *(undefined1 *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8);
      }
      iVar8 = (int)*(char *)(DAT_00645d00 * 0x606 + 0x7e + DAT_00638ba8);
      if (iVar8 >= 100) {
        iVar8 = 100;
      }
      if (iVar8 < 1) {
        iVar8 = 0;
      }
      FUN_0049d850(iVar1,iVar5,0x3c,0x11);
      if (bVar2) {
        FUN_00476150(iVar1 + 0x16,iVar5,0x1f,0x11,iVar8,
                     (int)*(char *)(DAT_00645d00 * 0x606 + 0x7f + DAT_00638ba8),0x1c);
        sprintf(local_cc,&DAT_0071884c,iVar8);
        iVar3 = FUN_00407d40(local_cc,0,iVar3 + -0x13,0);
        FUN_004039a0(local_cc,(iVar1 + 0x35) - iVar3);
      }
      if (param_2 != 0) {
        FUN_0044d6a0(iVar1,iVar5,0x3c,0x1e);
      }
    }
    if ((((param_1 & 8) != 0) && ((iVar3 = FUN_0044ff50(0x28), iVar3 + 0) != -1)) && (DAT_00645d00 != -1))
    {
      iVar1 = *(int *)(&DAT_00692f74 + iVar3 * 0x40);
      iVar3 = *(int *)(&DAT_00692f78 + iVar3 * 0x40);
      iVar5 = iVar3 + -0x16;
      iVar8 = (int)*(char *)((uint)*(byte *)(DAT_00645d00 * 0x606 + 0x511 + DAT_00638ba8) * 3 +
                             DAT_00645d00 * 0x606 + 0x519 + DAT_00638ba8);
      if (iVar8 >= 100) {
        iVar8 = 100;
      }
      sprintf(local_cc,&DAT_00718850,iVar8);
      FUN_0049d850(iVar1,iVar5,0x3c,0x11);
      if (bVar2) {
        FUN_00476150(iVar1 + 0x14,iVar5,0x21,0x11,iVar8,100,0x1c);
        iVar3 = FUN_00407d40(local_cc,0,iVar3 + -0x13,0);
        FUN_004039a0(local_cc,(iVar1 + 0x35) - iVar3);
      }
      if (param_2 != 0) {
        FUN_0044d6a0(iVar1,iVar5,0x3c,0x1e);
      }
    }
    if ((param_1 & 0x40) != 0) {
      FUN_0049d850(2,0x192,0x14,0x14);
      FUN_004097f0(0x27 - (uint)DAT_0066d3b2,0,0x192,0x1e,0x1c,&DAT_00651b80);
      if (DAT_00645d00 >= 0) {
        if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x8e) ||
           (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82)) {
          FUN_004039a0(&DAT_00718858,8,0x198,0);
        }
        else if ((DAT_0066dc37 < 4) || ((DAT_0066e508 & 8) != 0)) {
          FUN_004039a0(&DAT_0071885c,8,0x198,0);
        }
        else if (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
          FUN_004039a0(&DAT_00718860,8,0x198,0);
        }
        else if (((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
                 (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
                (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
          FUN_004039a0(&DAT_00718864,8,0x198,0);
        }
        else {
          iVar3 = (int)*(short *)(DAT_00645d00 * 0x606 + 0xc + DAT_00638ba8) + (int)DAT_0066d24e;
          if (iVar3 < 9) {
            FUN_004037b0(iVar3 + 1,8,0x198,0);
          }
          else {
            FUN_004037b0(iVar3 + 1,6,0x198,0);
          }
        }
      }
      if (param_2 != 0) {
        FUN_0044d6a0(0,0x192,0x20,0x20);
      }
    }
    if ((param_1 & 0x200) != 0) {
      FUN_00520f60((int)DAT_0066d266,(int)DAT_0066d1ac,param_2);
    }
  }
}
