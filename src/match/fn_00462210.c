// MATCH: partial (masked 79.6%, 87 differ)
// Oracle function at virtual address 0x00462210. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f74;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb5c;
extern unsigned char DAT_0069eb5e;
extern unsigned char DAT_0069eb6d;
extern char DAT_0069ebcc;
extern unsigned char DAT_0069ebf2;
extern char DAT_0069eeb4;
extern char DAT_006b2250;
extern char DAT_006b3d28;
extern int DAT_006be730;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern unsigned char DAT_00715f80;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_0040d630(unsigned int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00450650(void);
int FUN_00450770(void);
int FUN_00450ad0(void);
int FUN_00453950();
int FUN_00461900(void);
int FUN_00461de0(int param_1);
int FUN_00461ed0(int param_1);
int FUN_00461fe0(int param_1);
int FUN_00462050(int param_1,int param_2);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
char *FUN_004a6370(int param_1);
int sprintf();

void FUN_00462210(void)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
  } s;
  int iVar1;
  unsigned char *pbVar2;
  short *psVar3;
  unsigned int iVar6;
  unsigned int iVar7;
  int local_160;
  byte local_15c;
  byte local_158;
  int local_154;
  uint local_150;
  int local_144;
  char local_130 [300];
  
  local_144 = 0;
  iVar7 = (DAT_00717610 + -5) % 3;
  if (DAT_006e8ef0 == '\n') {
    local_154 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
  }
  else {
    local_154 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
  }
  iVar1 = (local_154 * 1) + DAT_0069c994;
  pbVar2 = &DAT_0069ebcc + DAT_006dc7e0 * 0xe78 + iVar1;
  psVar3 = (short *)(&DAT_0069eeb4 + DAT_006dc7e0 * 0xe78);
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    FUN_00453950();
    break;
  case 2:
    if (DAT_0069c994 == 0) {
      DAT_0069c994 = 0xb;
      DAT_0069c998 = 7;
    }
    else {
      DAT_0069c994 = 0;
      DAT_0069c998 = 9;
    }
    FUN_00461900();
    break;
  case 3:
    if (0 < *psVar3) {
      (*psVar3)--;
    }
    FUN_00461de0(1);
    break;
  case 4:
    if (*psVar3 < 100) {
      (*psVar3)++;
    }
    FUN_00461de0(1);
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      local_160 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_160 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (local_160 >= 100) {
      FUN_00450ad0();
    }
    else {
      if ((uint)*(byte *)((uint)(byte)(&DAT_00715f80)[iVar1] + DAT_006dc7e0 * 0xe78 + 0x69f16b +
                         iVar1 * 0x10) == (byte)(&DAT_00715f80)[iVar1] - 1) {
        FUN_00450770();
        DAT_00717610 = 9999;
        LoadStringA(DAT_006f7348,0x67,&DAT_006e8a00,0xff);
        LoadStringA(DAT_006f7348,0x1f2c,&DAT_006dace0,0xff);
        s.slot0 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,s.slot0,&DAT_006e8a00,0);
      }
      else if ((byte)(&DAT_0069eb6d)[DAT_006dc7e0 * 0xe78 + iVar1] < 10) {
        if ((&DAT_0069ebf2)[DAT_006dc7e0 * 0xe78 + iVar1] == '\x01') {
          local_144 = 1;
        }
        else if (iVar1 <= 7) {
          if ((&DAT_0069eb5e)[DAT_006dc7e0 * 0xe78] == '\x02') {
            local_144 = 1;
          }
          else {
            local_144 = 2;
          }
        }
        else if ((&DAT_0069eb5c)[DAT_006dc7e0 * 0xe78] == '\x02') {
          local_144 = 1;
        }
        else {
          local_144 = 2;
        }
        if (local_144 == 2) {
          local_150 = *(int *)(&DAT_006b2250 +
                              (((uint)(byte)(&DAT_00715f80)[iVar1] + iVar1 * 0x10) * 3 + -3) * 2) *
                      2;
          if (local_150 < 1000) {
            local_150 = 1000;
          }
          LoadStringA(DAT_006f7348,0x1d27,&DAT_006dace0,0xff);
          s.slot1 = &DAT_006dace0;
          sprintf(local_130,s.slot1,FUN_004a6370(local_150));
          iVar6 = DAT_00717610;
          FUN_00450770();
          DAT_00717610 = 9999;
          LoadStringA(DAT_006f7348,0x1d28,&DAT_006dace0,0xff);
          s.slot2 = &DAT_006dace0;
          if (FUN_0044d760(DAT_006e932c,local_130,s.slot2,4) == 6) {
            FUN_00475390((int)DAT_006dc7e0,0xf,local_150);
            (&DAT_0069ebf2)[DAT_006dc7e0 * 0xe78 + iVar1] = 1;
            FUN_0040d630(1);
            DAT_00717610 = iVar6;
            FUN_00450650();
          }
          else {
            local_144 = 0;
            FUN_00450770();
          }
        }
        if (local_144 != 0) {
          DAT_006b3d28 = 1;
          if (iVar7 == 2) {
            iVar1 = (DAT_006be730 - *(int *)(&DAT_00692f74 + DAT_00717610 * 0x40)) + -0x19;
            iVar6 = FUN_00461fe0((int)DAT_006dc7e0);
            iVar6 = iVar6 + (int)*pbVar2;
            iVar7 = iVar6;
            if (iVar1 <= iVar6) {
              iVar7 = iVar1;
            }
            if (iVar7 < 1) {
              iVar7 = 0;
            }
            if (iVar6 == iVar7 || iVar6 - iVar7 < 0) {
              local_158 = (byte)iVar6;
              *pbVar2 = local_158;
            }
            else {
              local_15c = (byte)iVar7;
              *pbVar2 = local_15c;
            }
          }
          else if ((iVar7 == 0) && ((iVar1 = FUN_00461fe0((int)DAT_006dc7e0), 0 + 0) < iVar1)) {
            (*pbVar2)++;
          }
          else if ((iVar7 == 1) && (*pbVar2 != 0)) {
            (*pbVar2)--;
          }
          FUN_00462050(local_154,1);
          FUN_00461ed0(1);
          if (local_144 == 2) {
            FUN_00450770();
          }
        }
      }
      else {
        FUN_00450770();
        DAT_00717610 = 9999;
        LoadStringA(DAT_006f7348,0x67,&DAT_006e8a00,0xff);
        LoadStringA(DAT_006f7348,0x23a6,&DAT_006dace0,0xff);
        s.slot3 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,s.slot3,&DAT_006e8a00,0);
      }
    }
    break;
  }
}
