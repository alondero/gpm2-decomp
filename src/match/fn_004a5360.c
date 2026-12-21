// MATCH: partial (masked 97.7%, 21 differ)
// Oracle function at virtual address 0x004a5360. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00007f02;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned char DAT_0064604e;
extern char DAT_006514e0;
extern char DAT_006514e2;
extern char DAT_006514e4;
extern char DAT_006514e6;
extern char DAT_006514e8;
extern char DAT_006514ea;
extern unsigned char DAT_006514ec;
extern char DAT_006515b0;
extern char DAT_006515b2;
extern char DAT_006515b4;
extern char DAT_006515b6;
extern char DAT_006515b8;
extern char DAT_006515ba;
extern char DAT_006515bc;
extern char DAT_006515be;
extern char DAT_006515c0;
extern char DAT_006515c2;
extern char DAT_006515c4;
extern char DAT_006515c6;
extern char DAT_006515c8;
extern char DAT_006515cc;
extern char DAT_006515d0;
extern char DAT_006515d4;
extern unsigned char DAT_0065160f;
extern unsigned char DAT_00651610;
extern unsigned char DAT_00651611;
extern unsigned short DAT_0066d264;
extern unsigned short DAT_0066e508;
extern int DAT_0069c994;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb59;
extern unsigned char DAT_0069f2a1;
extern char DAT_0069f512;
extern short DAT_006ac454;
extern char DAT_006b2e32;
extern char DAT_006b2e34;
extern char DAT_006b47fa;
extern int DAT_006be738;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern short DAT_00716120;
extern char DAT_007168d8;
extern int DAT_0071760c;
extern char DAT_00718b28;
extern char DAT_00718b2c;
extern char DAT_00718b30;
extern char DAT_00718b34;
int FUN_00407550();
int FUN_0041de80(undefined4 param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044e0e0(int a1, int a2, int a3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044ead0(int a1);
int FUN_00450010(int param_1);
int FUN_00480000(int param_1);
int FUN_004a51a0(void);
int FUN_004a6590(void);
int FUN_004a68a0(void);
int FUN_004a7600(int param_1);
int FUN_004a7780();
int FUN_004a8310(void);
int FUN_00509e50(int param_1);
int FUN_00530970();

void FUN_004a5360(void)

{
  int sVar1;
  int sVar2;
  int iVar3;
  int local_68;
  int local_60;
  int local_58;
  int local_54;
  int local_50;
  undefined4 local_4c [18];
  
  local_60 = 0;
  local_4c[0] = 0x31;
  local_4c[1] = 0x71;
  local_4c[2] = 0x32;
  local_4c[3] = 0x77;
  local_4c[4] = 0x33;
  local_4c[5] = 0x65;
  local_4c[6] = 0x34;
  local_4c[7] = 0x72;
  local_4c[8] = 0x35;
  local_4c[9] = 0x74;
  local_4c[10] = 0x36;
  local_4c[0xb] = 0x79;
  local_4c[0xc] = 0x37;
  local_4c[0xd] = 0x75;
  local_4c[0xe] = 0x38;
  local_4c[0xf] = 0x69;
  local_4c[0x10] = 0x39;
  local_4c[0x11] = 0x6f;
  if ((DAT_0057b2ee == 2) && (DAT_0057b2e6 != 0)) {
    SetTimer(DAT_006e932c,0x1e,4000,(TIMERPROC)0x0);
  }
  DAT_0069c994 = 0;
  if (DAT_0057b2ee != 0) {
    DAT_0069c994 = (int)DAT_006dc7e0;
  }
  else {
    FUN_004a7780();
  }
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    FUN_00509e50(&DAT_00007f02);
    FUN_00480000(8);
    DAT_006dc704 = DAT_006be738;
    FUN_00509e50(0x7f00);
  }
  if ((DAT_0069eb24 == 0) && (DAT_00716120 == 0x7cc)) {
    FUN_004a51a0();
  }
  for (; local_60 < 0xd; local_60 = local_60 + 1) {
    sVar1 = *(short *)(&DAT_006514e0 + local_60 * 0xe);
    *(short *)(&DAT_006515bc + local_60 * 0x62) = FUN_0041de80(local_60,4) + 1;
    if (*(short *)(&DAT_006515bc + local_60 * 0x62) < sVar1) {
      sVar1 = *(short *)(&DAT_006515bc + local_60 * 0x62);
    }
    *(short *)(&DAT_006515b0 + local_60 * 0x62) = sVar1;
    sVar1 = *(short *)(&DAT_006514e2 + local_60 * 0xe);
    *(short *)(&DAT_006515be + local_60 * 0x62) = FUN_0041de80(local_60,5) + 1;
    if (*(short *)(&DAT_006515be + local_60 * 0x62) < sVar1) {
      sVar1 = *(short *)(&DAT_006515be + local_60 * 0x62);
    }
    *(short *)(&DAT_006515b2 + local_60 * 0x62) = sVar1;
    sVar1 = *(short *)(&DAT_006514e4 + local_60 * 0xe);
    *(short *)(&DAT_006515c0 + local_60 * 0x62) = FUN_0041de80(local_60,6) + 1;
    if (*(short *)(&DAT_006515c0 + local_60 * 0x62) < sVar1) {
      sVar1 = *(short *)(&DAT_006515c0 + local_60 * 0x62);
    }
    *(short *)(&DAT_006515b4 + local_60 * 0x62) = sVar1;
    local_50 = 0;
    for (local_68 = 0; local_68 < 3; local_68 = local_68 + 1) {
      if (*(short *)(&DAT_006b47fa + local_68 * 0x90 + local_60 * 0x1b0) != -1) {
        local_50 = local_50 + 1;
      }
    }
    sVar1 = *(short *)(&DAT_006514e6 + local_60 * 0xe);
    if (FUN_004417d0(local_60,2) != 0) {
      *(undefined2 *)(&DAT_006515c2 + local_60 * 0x62) = 3;
    }
    else {
      *(undefined2 *)(&DAT_006515c2 + local_60 * 0x62) = 2;
    }
    if (*(short *)(&DAT_006515c2 + local_60 * 0x62) < sVar1) {
      sVar1 = *(short *)(&DAT_006515c2 + local_60 * 0x62);
    }
    *(short *)(&DAT_006515b6 + local_60 * 0x62) = sVar1;
    *(short *)(&DAT_006515c4 + local_60 * 0x62) = (short)local_50;
    *(short *)(&DAT_006515b8 + local_60 * 0x62) =
        local_50 <= *(short *)(&DAT_006514e8 + local_60 * 0xe) ?
        (short)local_50 : *(short *)(&DAT_006514e8 + local_60 * 0xe);
    *(undefined2 *)(&DAT_006515c6 + local_60 * 0x62) = 100;
    *(undefined2 *)(&DAT_006515ba + local_60 * 0x62) =
         *(undefined2 *)(&DAT_006514ea + local_60 * 0xe);
    (&DAT_0065160f)[local_60 * 0x62] = 0;
    (&DAT_00651611)[local_60 * 0x62] = 0;
    for (local_68 = 0; local_68 < 0x1a; local_68 = local_68 + 1) {
      if (*(short *)(&DAT_006b2e34 + local_68 * 0x1a) == local_60) {
        ++(&DAT_0065160f)[local_60 * 0x62];
        if (*(short *)(&DAT_006b2e32 + local_68 * 0x1a) == DAT_006ac454) {
          (&DAT_00651611)[local_60 * 0x62] = 1;
        }
      }
    }
    (&DAT_00651610)[local_60 * 0x62] = (&DAT_006514ec)[local_60 * 0xe];
    *(undefined2 *)(&DAT_006515d4 + local_60 * 0x62) = 0;
    iVar3 = *(int *)(&DAT_007168d8 +
                    (uint)(byte)(&DAT_0069eb59)[local_60 * 0xe78] * 0x54 + DAT_006ac454 * 4);
    *(uint *)(&DAT_006515c8 + local_60 * 0x62) = (uint)(iVar3 * 0x12) / 100 / 20;
    *(uint *)(&DAT_006515cc + local_60 * 0x62) = (uint)(iVar3 * 0x36) / 100 / 3;
    *(uint *)(&DAT_006515d0 + local_60 * 0x62) = (uint)(iVar3 * 0x1c) / 100 / 100;
    *(undefined4 *)(&DAT_0069f512 + local_60 * 0xe78) = 0;
  }
  DAT_0069c994 = -1;
  if (DAT_0057b2ee != 0) {
    if ((&DAT_0069f2a1)[DAT_006dc7e0 * 0xe78] == '\0') {
      DAT_0069c994 = (int)DAT_006dc7e0;
    }
    else {
      FUN_00530970();
      return;
    }
  }
  else {
    for (local_68 = 0; local_68 < 0xd; local_68 = local_68 + 1) {
      if ((&DAT_0069f2a1)[local_68 * 0xe78] != '\0') {
        *(undefined2 *)(&DAT_006515d4 + local_68 * 0x62) = 1;
      }
      else {
        if ((&DAT_0069eb3b)[local_68 * 0xe78] == '\x01') {
          DAT_0069c994 = local_68;
          local_68 = 0xd;
        }
        else {
          *(undefined4 *)(&DAT_0069f512 + local_68 * 0xe78) = FUN_004a7600(local_68);
        }
      }
    }
  }
  if (DAT_0069c994 == -1) {
    FUN_004a8310();
    FUN_00480000(4);
  }
  else {
    DAT_0066d264 = 0;
    DAT_0066e508 = DAT_0066e508 & 0xffef;
    DAT_0064604e = 0;
    FUN_0044e0e0((void *)FUN_004a6590,(void *)FUN_004a68a0,(void *)FUN_00407550);
    local_54 = 0x78;
    for (local_68 = 0; local_68 < 7; local_68 = local_68 + 1) {
      if (local_68 >= 4) {
        if (local_68 >= 6) {
          local_58 = local_68 * 0x14 + 0xa0;
        }
        else {
          local_58 = local_68 * 0x14 + 0x82;
        }
      }
      else {
        local_58 = local_68 * 0x14 + 100;
      }
      FUN_0044e240(0,&DAT_00718b28,local_54 + 0x82,local_58 + -2,0,local_4c[local_68 * 2],0,0,8);
      FUN_0044e240(0,&DAT_00718b2c,local_54 + 0x6e,local_58 + -2,0,local_4c[local_68 * 2 + 1],0,0,0x10);
      FUN_0044e980(0,local_54 + -10,local_58,0x78,0x10);
    }
    FUN_0044e240(0,&DAT_00718b30,0x23a,0x199,2,0x400d,1,7,0);
    FUN_0044e240(0,&DAT_00718b34,500,0x199,2,0x401b,1,9,0);
    if (DAT_0057b2ee != 0) {
      FUN_00450010(DAT_0071760c + -1);
    }
    FUN_0044ead0(0);
  }
}
