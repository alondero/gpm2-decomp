// MATCH: partial (masked 87.9%, 45 differ)
// Oracle function at virtual address 0x00429170. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern char DAT_0069f2a2;
extern char DAT_0069f4ec;
extern char DAT_006adb21;
extern char DAT_006adb22;
extern char DAT_006adb29;
extern int DAT_006b7414;
extern int DAT_006b7420;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern int DAT_006b7578;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(byte param_1);
undefined * FUN_004087b0(int param_1);
int FUN_00413200(void);
int FUN_00425900(int param_1);
undefined4 FUN_00429720(int param_1);
int FUN_004297a0(void);
int FUN_00429910(void);
undefined4 FUN_0042b270(undefined4 param_1,undefined4 param_2);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
int sprintf();

void FUN_00429170(void)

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
  uint uVar3;
  uint uVar4;
  char local_168 [352];
  uint local_8;
  
  if (DAT_00715090 == 0) {
    iVar1 = FUN_00429720(DAT_006b7424);
    if (iVar1 == 0) {
      FUN_004297a0();
      LoadStringA(DAT_006f7348,0x220f,&DAT_006dace0,0xff);
      s.slot0 = &DAT_006dace0;
      uVar2 = FUN_004087b0(DAT_006b7424);
      sprintf(local_168,s.slot0,uVar2);
      LoadStringA(DAT_006f7348,0x1b6c,&DAT_006e8a00,0xff);
      s.slot1 = &DAT_006e8a00;
      FUN_0044d760(DAT_006e932c,local_168,s.slot1,0);
      FUN_00406e20(4);
      FUN_00413200();
      return;
    }
    if (DAT_006b7414 < *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78)) {
      FUN_00406e20(4);
      switch(DAT_006e9328) {
      case 4:
        FUN_00475390((int)DAT_006dc7e0,0xb,DAT_006b7414);
        break;
      case 5:
        FUN_00475390((int)DAT_006dc7e0,0xc,DAT_006b7414);
        break;
      case 6:
        FUN_00475390((int)DAT_006dc7e0,0xd,DAT_006b7414);
        break;
      case 7:
        FUN_00475390((int)DAT_006dc7e0,10,DAT_006b7414);
        break;
      case 8:
        if ((DAT_006e8b04 != 0xe) && ((byte)(&DAT_006adb29)[DAT_0069c994 * 0xae] >= 8)) {
          DAT_006b7420 = 8;
          DAT_006b7578 = DAT_0069c994;
          FUN_00425900(0x48);
          return;
        }
        FUN_00475390((int)DAT_006dc7e0,0xe,DAT_006b7414);
        break;
      }
      (&DAT_0069f2a2)[DAT_006dc7e0 * 0xe78]++;

      FUN_00429910();
    }
    else {
      FUN_00406e20(0);
      LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x2419,&DAT_006dace0,0xff);
      s.slot2 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,s.slot2,&DAT_006e8a00,0);
    }
  }
  else if (DAT_00715090 == 1) {
    if (DAT_006e8b04 != 0xe) {
      iVar1 = FUN_00429720(DAT_006b7424);
      if (iVar1 == 0) {
        FUN_00406e20(0);
        return;
      }
      if (((&DAT_006adb29)[DAT_006b7568 * 0xae] + 0) != (&DAT_006adb29)[DAT_006b7424 * 0xae]) {
        FUN_00406e20(4);
        if ((byte)(&DAT_006adb29)[DAT_006b7424 * 0xae] < ((byte)(&DAT_006adb29)[DAT_006b7568 * 0xae] + 0))
        {
          FUN_00425900(0x4a);
          return;
        }
        FUN_00425900(0x49);
        return;
      }
      uVar3 = (uint)(byte)(&DAT_006adb21)[DAT_006b7568 * 0xae];
      local_8 = (uint)(byte)(&DAT_006adb22)[DAT_006b7568 * 0xae];
      uVar4 = FUN_0042b270(uVar3,local_8);
      if (uVar4 < *(uint *)(&DAT_0069f4ec + uVar3 * 0xe78)) {
        FUN_00475390(uVar3,0xe,uVar4);
        FUN_004297a0();
        LoadStringA(DAT_006f7348,0x220f,&DAT_006dace0,0xff);
        s.slot3 = &DAT_006dace0;
        uVar2 = FUN_004087b0(DAT_006b7424);
        sprintf(local_168,s.slot3,uVar2);
        LoadStringA(DAT_006f7348,0x1b6c,&DAT_006e8a00,0xff);
        s.slot4 = &DAT_006e8a00;
        FUN_0044d760(DAT_006e932c,local_168,s.slot4,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
        LoadStringA(DAT_006f7348,0x2419,&DAT_006dace0,0xff);
        s.slot5 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,s.slot5,&DAT_006e8a00,0);
      }
    }
    FUN_00406e20(0);
  }
  else {
    FUN_00406e20(0);
  }
  if (DAT_00715090 != 2) {
    FUN_00413200();
  }
}
