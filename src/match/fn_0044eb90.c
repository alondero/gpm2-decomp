// MATCH: partial (masked 89.7%, 66 differ)
// Oracle function at virtual address 0x0044eb90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00651b80;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_00692f6c;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned char DAT_00692f84;
extern unsigned char DAT_00692f8c;
extern unsigned char DAT_00692f90;
extern char DAT_00692f94;
extern unsigned char DAT_00692f98;
extern unsigned char DAT_00692f9c;
extern unsigned char DAT_00692fa0;
extern unsigned char DAT_00692fa4;
extern unsigned char DAT_00692fa8;
extern unsigned char DAT_00692fac;
extern unsigned int DAT_00695f14;
extern unsigned char DAT_006b9560;
extern unsigned char DAT_006db300;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006dfb10;
extern unsigned int DAT_006f7350;
extern unsigned int DAT_006f7378;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_00409980(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5, int param_6,int param_7);
int FUN_0044ac50(int param_1,byte param_2);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044f3c0(int param_1,byte param_2,int param_3);
int FUN_0046f3a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0044eb90(int param_1,uint param_2)

{
  struct {
    int iVar1;
    int iVar2;
    bool bVar3;
    int local_34;
    int local_18;
    int local_14;
    int local_10;
    uint local_c;
    uint local_8;
  } s;
  
  s.local_10 = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  s.iVar1 = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  s.iVar2 = *(int *)(&DAT_00692f98 + param_1 * 0x40);
  if (param_1 != -1) {
  }
  else {
    return;
  }
  if (param_1 != 9999) {
  }
  else {
    return;
  }
  if ((((&DAT_00692fac)[param_1 * 0x40] & 1) == 1) && (((&DAT_00692fac)[param_1 * 0x40] & 2) == 0))
  {
    return;
  }
  if (((*(int *)(&DAT_00692f70 + param_1 * 0x40) != 4) &&
      (*(int *)(&DAT_00692f70 + param_1 * 0x40) != 9)) &&
     (*(int *)(&DAT_00692f70 + param_1 * 0x40) != 10)) {
    s.bVar3 = (param_2 & 0x40) == 0;
    if (s.bVar3) {
      s.local_14 = *(int *)(&param_1 + DAT_00692f94 * 0x40);
    }
    else {
      s.local_14 = *(int *)(&DAT_00692f90 + param_1 * 0x40);
    }
    s.local_8 = (uint)!s.bVar3;
    s.local_c = (uint)!s.bVar3;
    if (((*(int *)(&DAT_00692f70 + param_1 * 0x40) == 8) ||
        (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 0x10)) ||
       (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 0x20)) {
      FUN_004097f0(s.local_14,s.local_10,s.iVar1,0x14,0x14,&DAT_006db300);
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),0x14,0x14);
      return;
    }
    if (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 0x11) {
      FUN_004097f0(s.local_14,s.local_10,s.iVar1,0x1e,0x1c,&DAT_00651b80);
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f7c + param_1 * 0x40),0x1e);
      return;
    }
    if (*(int *)(&DAT_00692f70 + param_1 * 0x40) == -0x8000) {
      FUN_004097f0(s.local_14,s.local_10,s.iVar1,
                   *(int *)(&DAT_00692f7c + param_1 * 0x40) -
                   *(int *)(&DAT_00692f74 + param_1 * 0x40),0x14,DAT_006f7350);
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f7c + param_1 * 0x40),0x14);
      return;
    }
    if ((*(int *)(&DAT_00692f70 + param_1 * 0x40) == 2) &&
       (*(int *)(&DAT_00692f98 + param_1 * 0x40) == -2)) {
      if (((&DAT_00692fac)[param_1 * 0x40] & 1) == 1) {
        return;
      }
      FUN_004097f0(s.local_14,s.local_10,s.iVar1,0x20,0x20,&DAT_006dfb10);
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d670(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692fa8 + param_1 * 0x40),
                   *(int *)(&DAT_00692f80 + param_1 * 0x40) + 1);
      return;
    }
    if (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 3) {
      FUN_0046f3a0(param_1,*(undefined4 *)(&DAT_00692f8c + param_1 * 0x40),
                   &DAT_00690a10 + param_1 * 0x32,*(undefined4 *)(&DAT_00692f90 + param_1 * 0x40));
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d670(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692fa8 + param_1 * 0x40),
                   *(int *)(&DAT_00692f80 + param_1 * 0x40) + 1);
      return;
    }
    if (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 0xb) {
      FUN_0044ac50(param_1,0);
      if (DAT_00695f14 == param_1) {
        FUN_0044f3c0(param_1,param_2,0);
      }
      if ((param_2 & 4) != 0) {
        return;
      }
      FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),0x3c,0x2c);
      return;
    }
    if (*(int *)(&DAT_00692f84 + param_1 * 0x40) == 0) {
      FUN_004097f0(s.local_14,s.local_10,s.iVar1,0x20,0x20,&DAT_006dfb10);
      s.local_18 = s.local_10;
      if (0 < s.iVar2) {
        for (s.local_34 = 0; s.local_34 < (s.iVar2 + 0); s.local_34 = s.local_34 + 1) {
          s.local_18 = s.local_18 + 0x20;
          FUN_004097f0(s.local_14 + 1,s.local_18,s.iVar1,0x20,0x20,&DAT_006dfb10);
        }
      }
      FUN_004097f0(s.local_14 + 2,s.local_18 + 0x20,s.iVar1,0x20,0x20,&DAT_006dfb10);
    }
    else {
      if (*(int *)(&DAT_00692f9c + param_1 * 0x40) == 0x81) {
        if (s.local_14 >= 0) {
          FUN_00409980(s.local_14,s.local_10,s.iVar1,0x3c,0x2c,DAT_00692f6c,0xe);
        }
        else {
          FUN_00409980(-1 - s.local_14,s.local_10,s.iVar1,0x3c,0x2c,DAT_006f7378,0xe);
        }
      }
      else if (s.local_14 < 0) {
        FUN_004097f0(-1 - s.local_14,s.local_10,s.iVar1,0x3c,0x2c,DAT_006f7378);
      }
      else {
        FUN_004097f0(s.local_14,s.local_10,s.iVar1,0x3c,0x2c,DAT_00692f6c);
      }
      if (((&DAT_00692fac)[param_1 * 0x40] & 2) == 2) {
        FUN_004091c0(0,s.local_10 + 10,s.iVar1 + 4,0x28,0x24,&DAT_006b9560);
      }
      if (DAT_00695f14 == param_1) {
        FUN_0044f3c0(param_1,param_2,0);
      }
    }
    DAT_006dd4f8 = 0xb;
    if (*(int *)(&DAT_00692f70 + param_1 * 0x40) == 2) {
      s.local_10 = s.local_10 + 0x28;
      FUN_004039a0(&DAT_00690a10 + param_1 * 0x32,s.local_10,s.iVar1 + 8,0xb);
    }
    else {
      s.local_10 = *(int *)(&DAT_00692f8c + param_1 * 0x40) + s.local_8;
      FUN_004039a0(&DAT_00690a10 + param_1 * 0x32,s.local_10,
                   *(int *)(&DAT_00692f78 + param_1 * 0x40) + s.local_c + 8,0xb);
    }
    if (*(int *)(&DAT_00692fa0 + param_1 * 0x40) != 0) {
      FUN_00405530(*(int *)(&DAT_00692fa4 + param_1 * 0x40) + s.local_10 + -1,
                   *(int *)(&DAT_00692f78 + param_1 * 0x40) + s.local_c + 0x13,
                   *(int *)(&DAT_00692fa0 + param_1 * 0x40) +
                   *(int *)(&DAT_00692fa4 + param_1 * 0x40) + s.local_10 + -1,
                   *(int *)(&DAT_00692f78 + param_1 * 0x40) + s.local_c + 0x13,10);
      FUN_00405530(*(int *)(&DAT_00692fa4 + param_1 * 0x40) + s.local_10,
                   *(int *)(&DAT_00692f78 + param_1 * 0x40) + s.local_c + 0x14,
                   *(int *)(&DAT_00692fa0 + param_1 * 0x40) +
                   *(int *)(&DAT_00692fa4 + param_1 * 0x40) + s.local_10,
                   *(int *)(&DAT_00692f78 + param_1 * 0x40) + s.local_c + 0x14,0xb);
    }
  }
  if ((param_2 & 4) == 0) {
    FUN_0044d670(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + param_1 * 0x40),
                 *(undefined4 *)(&DAT_00692fa8 + param_1 * 0x40),
                 *(int *)(&DAT_00692f80 + param_1 * 0x40) + 4);
  }
}
