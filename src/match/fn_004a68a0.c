// MATCH: partial (masked 96.1%, 34 differ)
// Oracle function at virtual address 0x004a68a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define rand rand_hidden
#include <windows.h>
#undef memcpy
#undef rand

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
extern char DAT_006514e0;
extern char DAT_006514ec;
extern char DAT_006515b0;
extern char DAT_006515b2;
extern char DAT_006515b4;
extern char DAT_006515b6;
extern char DAT_006515b8;
extern char DAT_006515bc;
extern char DAT_006515be;
extern char DAT_006515c0;
extern char DAT_006515c2;
extern char DAT_006515c4;
extern char DAT_006515d4;
extern char DAT_00651610;
extern char DAT_0066dc37;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069eccc;
extern char DAT_0069f4ec;
extern char DAT_0069f512;
extern char DAT_006adb34;
extern char DAT_006b2e34;
extern char DAT_006b2e40;
extern char DAT_006b3d28;
extern int DAT_006be730;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
int FUN_0040b0a0(void);
int FUN_0040d760(void);
int FUN_004417d0(uint param_1,uint param_2);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_00451620(int param_1,int param_2);
int FUN_00480000(int param_1);
int FUN_004a3cf0(void);
int FUN_004a3d20(void);
int FUN_004a5ce0(int param_1,int param_2);
int FUN_004a7350(void);
int FUN_004a7600(int param_1);
int FUN_004a8310(void);
int FUN_005022a0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00507f90(undefined4 param_1);
int FUN_00530970(void);
int memcpy();
int rand();

void FUN_004a68a0(void)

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
  } s;
  int iVar1;

  undefined1 local_pad[12];

  byte cVar1;
  char *pcVar5;
  char *pcVar6;
  uint uVar2;
  uint uVar7;
  int iVar4;
  undefined2 local_20;
  undefined1 local_1e [14];
  uint local_10;
  int local_c;
  int local_8;
  
  switch(DAT_00717610) {
  case 1:
  case 4:
  case 7:
  case 10:
  case 0xd:
  case 0x10:
    local_c = (DAT_00717610 + -1) / 3;
    if (*(short *)(&DAT_006515b0 + local_c * 2 + DAT_0069c994 * 0x62) <
        *(short *)(&DAT_006515bc + local_c * 2 + DAT_0069c994 * 0x62)) {
      ++*(short *)(&DAT_006515b0 + local_c * 2 + DAT_0069c994 * 0x62);
      FUN_004a5ce0(local_c,1);
    }
    break;
  case 2:
  case 5:
  case 8:
  case 0xb:
  case 0xe:
  case 0x11:
    local_c = (DAT_00717610 + -2) / 3;
    if (0 < *(short *)(&DAT_006515b0 + local_c * 2 + DAT_0069c994 * 0x62)) {
      --*(short *)(&DAT_006515b0 + local_c * 2 + DAT_0069c994 * 0x62);
      FUN_004a5ce0(local_c,1);
    }
    break;
  case 3:
  case 6:
  case 9:
  case 0xc:
  case 0xf:
  case 0x12:
    local_c = (DAT_00717610 + -3) / 3;
    local_8 = (int)*(short *)(&DAT_006515bc + local_c * 2 + DAT_0069c994 * 0x62) *
              (DAT_006be730 + -0x78) / 100;
    local_8 = max(min((int)*(short *)(&DAT_006515bc + local_c * 2 + DAT_0069c994 * 0x62),
                      local_8 + 1), 0);
    *(short *)(&DAT_006515b0 + local_c * 2 + DAT_0069c994 * 0x62) = (short)local_8;
    FUN_004a5ce0(local_c,1);
    break;
  case 0x13:
    ++(&DAT_00651610)[DAT_0069c994 * 0x62];
    if ((byte)(&DAT_00651610)[DAT_0069c994 * 0x62] >= 5) {
      (&DAT_00651610)[DAT_0069c994 * 0x62] = 4;
    }
    FUN_004a5ce0(6,1);
    break;
  case 0x14:
    cVar1 = (&DAT_00651610)[DAT_0069c994 * 0x62];
    ((&DAT_00651610)[DAT_0069c994 * 0x62])--;
    if (cVar1 == '\0') {
      (&DAT_00651610)[DAT_0069c994 * 0x62] = 0;
    }
    FUN_004a5ce0(6,1);
    break;
  case 0x15:
    local_8 = (DAT_006be730 * 5 + -600) / 100;
    (&DAT_00651610)[DAT_0069c994 * 0x62] = (char)max(min(local_8, 4), 0);
    FUN_004a5ce0(6,1);
    break;
  case 0x17:
    FUN_0040d760();
    FUN_004a3cf0();
    FUN_004a3d20();
    DAT_0066dc37 = 0;
    FUN_0040b0a0();
    break;
  case 0x16:
    if ((*(short *)(&DAT_006515b8 + DAT_0069c994 * 0x62) < 2) &&
       (*(short *)(&DAT_006515c4 + DAT_0069c994 * 0x62) >= 2)) {
      LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
      s.slot0 = &DAT_006e8a00;
      pcVar5 = s.slot0;
      LoadStringA(DAT_006f7348,0x2401,&DAT_006dace0,0xff);
      s.slot1 = &DAT_006dace0;
      pcVar6 = s.slot1;
      FUN_0044d760(DAT_006e932c,pcVar6,pcVar5,0);
    }
    else if ((*(short *)(&DAT_006515b6 + DAT_0069c994 * 0x62) < 2) &&
            (*(short *)(&DAT_006515c2 + DAT_0069c994 * 0x62) >= 2)) {
      LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
      s.slot2 = &DAT_006e8a00;
      pcVar5 = s.slot2;
      LoadStringA(DAT_006f7348,0x2402,&DAT_006dace0,0xff);
      s.slot3 = &DAT_006dace0;
      pcVar6 = s.slot3;
      FUN_0044d760(DAT_006e932c,pcVar6,pcVar5,0);
    }
    else if (((int)*(short *)(&DAT_006515be + DAT_0069c994 * 0x62) +
              (int)*(short *)(&DAT_006515c0 + DAT_0069c994 * 0x62) +
              (int)*(short *)(&DAT_006515bc + DAT_0069c994 * 0x62) > 0xb) &&
            ((int)*(short *)(&DAT_006515b2 + DAT_0069c994 * 0x62) +
                  (int)*(short *)(&DAT_006515b4 + DAT_0069c994 * 0x62) +
                  (int)*(short *)(&DAT_006515b0 + DAT_0069c994 * 0x62) < 0xb)) {
      LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
      s.slot4 = &DAT_006e8a00;
      pcVar5 = s.slot4;
      LoadStringA(DAT_006f7348,0x2403,&DAT_006dace0,0xff);
      s.slot5 = &DAT_006dace0;
      pcVar6 = s.slot5;
      FUN_0044d760(DAT_006e932c,pcVar6,pcVar5,0);
    }
    else {
      DAT_006b3d28 = 1;
      uVar7 = FUN_004a7600(DAT_0069c994);
      if (*(uint *)(&DAT_0069f4ec + DAT_0069c994 * 0xe78) < uVar7) {
        LoadStringA(DAT_006f7348,0x1c5a,&DAT_006e8a00,0xff);
        s.slot6 = &DAT_006e8a00;
        pcVar5 = s.slot6;
        LoadStringA(DAT_006f7348,0x1c59,&DAT_006dace0,0xff);
        s.slot7 = &DAT_006dace0;
        pcVar6 = s.slot7;
        FUN_0044d8a0(DAT_006e932c,pcVar6,pcVar5,0x30);
        *(ushort *)(&DAT_006515d4 + DAT_0069c994 * 0x62) =
             *(short *)(&DAT_006515d4 + DAT_0069c994 * 0x62) | 1;
      }
      FUN_004a7350();
      *(undefined4 *)(&DAT_0069f512 + DAT_0069c994 * 0xe78) = FUN_004a7600(DAT_0069c994);
      for (local_c = 0; local_c < 0x1a; local_c = local_c + 1) {
        if (*(short *)(&DAT_006b2e34 + local_c * 0x1a) == DAT_0069c994) {
          local_10 = (uint)*(ushort *)(&DAT_0069eccc + DAT_0069c994 * 0xe78 + local_c * 2);
          if ((short)(ushort)(byte)(&DAT_00651610)[DAT_0069c994 * 0x62] >=
              *(short *)(&DAT_006b2e40 + local_c * 0x1a)) {
            local_10 = local_10 * 0x69;
          }
          else {
            if ((short)(ushort)(byte)(&DAT_00651610)[DAT_0069c994 * 0x62] <
                *(short *)(&DAT_006b2e40 + local_c * 0x1a)) {
              local_10 = local_10 * 0x5a;
            }
            else {
              local_10 = local_10 * 100;
            }
          }
          local_10 = local_10 / 100;
          *(short *)(&DAT_0069eccc + DAT_0069c994 * 0xe78 + local_c * 2) = (short)local_10;
        }
      }
      for (local_c = 0; local_c < 6; local_c = local_c + 1) {
        *(undefined2 *)(&DAT_006514e0 + local_c * 2 + DAT_0069c994 * 0xe) =
  iVar1 = (int)&DAT_006515b0;
             *(undefined2 *)(iVar1 + local_c * 2 + DAT_0069c994 * 0x62);
      }
      *(ushort *)(&DAT_006514ec + DAT_0069c994 * 0xe) =
           (ushort)(byte)(&DAT_00651610)[DAT_0069c994 * 0x62];
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        local_20 = (undefined2)DAT_0069c994;
        memcpy(local_1e,&DAT_006514e0 + DAT_0069c994 * 0xe,0xe);
        FUN_00506c40(0x8b,0,0xfc,0,&local_20,0x10);
        FUN_00507f90(0x5dc);
      }
      if (((*(short *)(&DAT_006515b6 + DAT_0069c994 * 0x62) == 3) &&
          ((rand() * 7) / 0x7fff == 0)) &&
         ((local_c = FUN_004417d0(DAT_0069c994,2)) != 0)) {
        if ((char)(&DAT_006adb34)[local_c * 0xae] < '\x01') {
          ++(&DAT_006adb34)[local_c * 0xae];
        }
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        }
        FUN_005022a0(local_c,9,1);
        FUN_00507f90(0x5dc);
      }
      if (DAT_0057b2ee != 0) {
        FUN_004a8310();
        FUN_00450010(DAT_00717610);
        FUN_00451620(DAT_00717610,1);
        FUN_00530970();
      }
      else {
        do {
          DAT_0069c994 = DAT_0069c994 + 1;
          if (DAT_0069c994 == 0xd) {
            FUN_004a8310();
            FUN_00480000(4);
            return;
          }
        } while ((&DAT_0069eb3b)[DAT_0069c994 * 0xe78] != '\x01');
        local_c = (int)DAT_006dc7e0;
        DAT_006dc7e0 = (short)DAT_0069c994;
        FUN_0040d760();
        FUN_0044ead0(0);
        DAT_006dc7e0 = (short)local_c;
      }
    }
    break;
  }
}
