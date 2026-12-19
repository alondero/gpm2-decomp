// MATCH: partial (masked 99.7%, 1 differ)
// Oracle function at virtual address 0x004771b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (short)(b))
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

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb50;
extern unsigned char DAT_0069ec10;
extern char DAT_0069f4ec;
extern char DAT_0069f626;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
undefined4 FUN_00407a50(int param_1,int param_2);
int FUN_00409dc0(char param_1);
int FUN_0040d630(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00450ad0(void);
int FUN_004752c0(int param_1,int param_2,int param_3);
int FUN_004757b0(void);
int FUN_00477030(void);
undefined4 FUN_004777f0(int param_1,int param_2);
int FUN_00477b50(void);
undefined * FUN_004a6370(undefined4 param_1);
int sprintf();

void FUN_004771b0(void)

{
  struct frame {
    int local_100;
    int local_fc;
    char *pcVar12;
    char *pcVar11;
    char *pcVar10;
    char *pcVar9;
    char *pcVar8;
    char *pcVar7;
    char *pcVar6;
    char *pcVar5;
    char *pcVar4;
    char *pcVar3;
    char *pcVar2;
    char *pcVar1;
    char text[200];
  } f;
  
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    if (DAT_0069c994 == -1) {
      LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
      f.pcVar1 = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1edf,&DAT_006dace0,0xff);
      f.pcVar2 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.pcVar2,f.pcVar1,0);
    }
    else if (0 < (int)(uint)(byte)(&DAT_0069ec10)[DAT_006dc7e0 * 0xe78]) {
      LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
      f.pcVar3 = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1edd,&DAT_006dace0,0xff);
      f.pcVar4 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.pcVar4,f.pcVar3,0);
    }
    else {
      LoadStringA(DAT_006f7348,0x1ee0,&DAT_006dace0,0xff);
      f.pcVar5 = &DAT_006dace0;
      sprintf(f.text,f.pcVar5,
              &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
              FUN_004a6370((6 - (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) * 10000));
      LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
      f.pcVar6 = &DAT_006e8a00;
      if (FUN_0044d760(DAT_006e932c,f.text,f.pcVar6,4) == 6) {
        FUN_004752c0((int)DAT_006dc7e0,0x16,
                     (6 - (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) * 10000);
        if ((6 - (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) * 10000 <
            *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78)) {
          FUN_00407a50((int)DAT_006dc7e0,
                       (6 - (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) * -10000);
          if (FUN_004777f0((int)DAT_006dc7e0,DAT_0069c994) == 0) {
            LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
            f.pcVar7 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348,0x1ee1,&DAT_006dace0,0xff);
            f.pcVar8 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c,f.pcVar8,f.pcVar7,0);
            *(ushort *)(&DAT_0069f626 + DAT_006dc7e0 * 0xe78) =
                 *(ushort *)(&DAT_0069f626 + DAT_006dc7e0 * 0xe78) |
                 1 << (byte)DAT_0069c994;
          }
          else {
            LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
            f.pcVar9 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348,0x25ee,&DAT_006dace0,0xff);
            f.pcVar10 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c,f.pcVar10,f.pcVar9,0);
            FUN_00477b50();
            return;
          }
        }
        else {
          LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
          f.pcVar11 = &DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x3b6a,&DAT_006dace0,0xff);
          f.pcVar12 = &DAT_006dace0;
          FUN_0044d760(DAT_006e932c,f.pcVar12,f.pcVar11,0);
        }
        FUN_0040d630(1);
      }
    }
    break;
  case 2:
    FUN_004757b0();
    break;
  default:
    if (DAT_006e8ef0 == 10) {
      f.local_fc = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      f.local_fc = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (f.local_fc - DAT_0069c994 != 0) {
      if (DAT_006e8ef0 == 10) {
        f.local_100 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        f.local_100 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if (f.local_100 < 100) {
        if (DAT_006e8ef0 == 10) {
          DAT_0069c994 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          DAT_0069c994 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        FUN_00477030();
        FUN_0044d6a0(0x32,0x6e,0x140,0x100);
        return;
      }
    }
    FUN_00450ad0();
    break;
  }
}
