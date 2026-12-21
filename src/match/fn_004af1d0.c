// MATCH: partial (masked 90.2%, 50 differ)
// Oracle function at virtual address 0x004af1d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#define strncmp strncmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcat
#undef strcmp
#undef strcpy
#undef strncmp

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

extern unsigned char DAT_0054ccb0;
extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned int DAT_00589fa8;
extern unsigned char DAT_0061b270;
extern unsigned short DAT_0061b33c;
extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b37d0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned char DAT_00716250;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_GPM__v2_00_XX_007191b8[];
extern char s_GPM__v2_00_XX_007191c8[];
int FUN_00430c60(void);
int FUN_0044c070(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004ada40(HFILE param_1,int param_2,int param_3);
int FUN_005032e0(uint param_1,uint param_2);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int memcpy();
int sprintf();
int strcat();
int strcmp();
int strcpy();
int strncmp();

undefined4 FUN_004af1d0(HFILE param_1)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
    char *slot4;
    char *slot5;
  } s;
  short iVar1;
  undefined4 uVar2;
  int aiStackY_20054 [32611];
  short local_280 [2];
  int aiStack_27c [4];
  undefined1 local_26c [280];
  short local_154 [2];
  char local_150 [252];
  int aiStack_54 [4];
  short local_44 [2];
  short local_40 [2];
  int local_3c;
  char local_38 [52];
  
  local_40[0] = 0xe;
  _lread(param_1,local_150,0xe);
  iVar1 = strncmp(local_150,s_GPM__v2_00_XX_007191b8,5);
  if (iVar1 != 0) {
    LoadStringA(DAT_006f7348,0x17b4,&DAT_006e8a00,0xff);
    LoadStringA(DAT_006f7348,0x17b3,&DAT_006dace0,0xff);
    s.slot5 = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,s.slot5,&DAT_006e8a00,0);
    uVar2 = 0;
  }
  else {
    strcpy(&DAT_0061b270,local_150);
    _lread(param_1,local_280,2);
    _lread(param_1,local_154,2);
    _lread(param_1,local_280,2);
    local_44[0] = local_280[0];
    _lread(param_1,local_40,2);
    if (local_280[0] != 0) {
      DAT_0061b33c = 1;
      LoadStringA(DAT_006f7348,0x3b1b,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x3b16,&DAT_006dace0,0xff);
      s.slot0 = &DAT_006dace0;
      sprintf(local_150,s.slot0,(int)local_40[0],&DAT_006e8a00);
      if ((DAT_0057b2ee == (&local_280)[0][0]) && (DAT_0057b2ea == local_40[0])) {
      }
      else {
        LoadStringA(DAT_006f7348,0x3b1f,&DAT_006dace0,0xff);
        s.slot1 = &DAT_006dace0;
        strcat(local_150,s.slot1);
        LoadStringA(DAT_006f7348,0x3b17,&DAT_006e8a00,0xff);
        s.slot2 = &DAT_006e8a00;
        FUN_0044d760(DAT_006e932c,local_150,s.slot2,0);
        return 0;
      }
      LoadStringA(DAT_006f7348,0x3b1e,&DAT_006dace0,0xff);
      s.slot3 = &DAT_006dace0;
      strcat(local_150,s.slot3);
    }
    memcpy(local_26c,&DAT_0054ccb0,0x118);
    for (local_280[0] = 0; local_280[0] < 4; local_280[0] = local_280[0] + 1) {
      aiStack_27c[local_280[0]] = 0;
    }
    for (local_280[0] = 0; local_280[0] < 4; local_280[0] = local_280[0] + 1) {
      _lread(param_1,local_38,0x14);
      aiStack_54[local_280[0]] = -1;
      for (local_3c = 0; local_3c < (DAT_0057b2ea + 0); local_3c = local_3c + 1) {
        iVar1 = strcmp(local_38,&DAT_0054ccb0 + local_3c * 0x46);
        if (iVar1 == 0) {
          aiStack_54[local_280[0]] = local_3c;
          aiStack_27c[local_3c] = 1;
        }
      }
    }
    if ((DAT_0057b2e6 == 0) && (DAT_0057b2ea >= 3)) {
      if (local_154[0] == 0) {
        for (local_280[0] = 0; local_280[0] < 4; local_280[0] = local_280[0] + 1) {
          aiStack_54[local_280[0]] = -1;
          aiStack_27c[local_280[0]] = 0;
        }
      }
      for (local_280[0] = 0; local_280[0] < DAT_0057b2ea; local_280[0] = local_280[0] + 1) {
        if (aiStack_54[local_280[0]] == -1) {
          for (local_3c = 0; local_3c < (DAT_0057b2ea + 0); local_3c = local_3c + 1) {
            if (aiStack_27c[local_3c] == 0) {
              aiStack_54[local_280[0]] = local_3c;
              aiStack_27c[local_3c] = 1;
              break;
            }
          }
        }
      }
    }
    DAT_0061b33c = 0;
    if ((DAT_0057b2ee != 0) && (local_44[0] == 0)) {
      LoadStringA(DAT_006f7348,0x3b17,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x3b1c,&DAT_006dace0,0xff);
      s.slot4 = &DAT_006dace0;
      iVar1 = FUN_0044d760(DAT_006e932c,s.slot4,&DAT_006e8a00,4);
      if (iVar1 == 7) {
        return 0;
      }
      FUN_00506c40(0x73,0,0xfe,0,local_44,2);
    }
    _lread(param_1,&DAT_0069eb30,0xca90);
    _lread(param_1,&DAT_006adb20,0x3504);
    _lread(param_1,&DAT_00716250,0xc);
    _lread(param_1,&DAT_006b37d0,0x2c);
    _lread(param_1,&DAT_0069e0f0,0x118);
    _lread(param_1,&DAT_006b1620,0x67b);
    _lread(param_1,&DAT_006b10e0,0x294);
    _lread(param_1,&DAT_006aceb0,0x294);
    _lread(param_1,&DAT_0069dc50,0x294);
    _lread(param_1,&DAT_006b30e0,0x294);
    _lread(param_1,&DAT_0069e890,0x140);
    _lread(param_1,&DAT_006b60d0,0x140);
    FUN_004ada40(param_1,&PTR_s_Flavio_Briatore_0071d168,0x10);
    _lread(param_1,&DAT_006b3d30,0x980);
    _lread(param_1,&DAT_006ac4e0,0x980);
    _lread(param_1,&DAT_006ad150,0x980);
    _lread(param_1,&DAT_0069d240,0x9c0);
    _lread(param_1,&DAT_006adb20,0x3504);
    _lread(param_1,&DAT_0069def0,0x200);
    iVar1 = strcmp(&DAT_0061b270,s_GPM__v2_00_XX_007191c8);
    if (iVar1 != 0) {
      FUN_00430c60();
    }
    if ((DAT_0057b2ee == 2) && (DAT_0057b2e6 == 0)) {
      for (local_280[0] = 0; local_280[0] < DAT_0057b2ea; local_280[0] = local_280[0] + 1) {
        if (aiStack_54[local_280[0]] != (int)local_280[0]) {
          for (local_3c = 0; local_3c < (DAT_0057b2ea + 0); local_3c = local_3c + 1) {
            if (aiStack_54[local_3c] == (int)local_280[0]) {
              FUN_005032e0(local_3c,(int)local_280[0]);
              local_40[0] = (short)aiStack_54[local_280[0]];
              aiStack_54[local_280[0]] = aiStack_54[local_3c];
              aiStack_54[local_3c] = (int)local_40[0];
              local_3c = DAT_0057b2ea;
            }
          }
        }
      }
      if (DAT_00589fa8 != 0) {
        FUN_0044c070();
      }
    }
    uVar2 = 1;
  }
}
