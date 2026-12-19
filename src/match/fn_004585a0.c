// MATCH: exact
// Oracle function at virtual address 0x004585a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_006909d8;
extern char DAT_00690e8e;
extern char DAT_00690a10;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b47f6;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_007178e8;
int FUN_00409dc0(char param_1);
int FUN_0042cbf0();
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ea90(int a1);
int FUN_00450770(void);
int FUN_00450ad0(void);
int FUN_00453950();
int FUN_00453a20(void);
undefined4 FUN_00459df0(int param_1);
int FUN_0045a3c0(void);
int FUN_0045d3f0(void);
int FUN_0045ebd0(void);
int FUN_0045f220(void);
int FUN_00462e60(char param_1);
int FUN_00464f30(int param_1);
int FUN_004655a0(int param_1,int param_2);
int FUN_00465780(int param_1);
int FUN_00467da0();
int FUN_0046d620(void);
int FUN_00477b50(void);
int FUN_00480000(int param_1);
int FUN_004c1760(int param_1, int param_2);
int FUN_005135d0(int a1, int a2, int a3);
int sprintf();

void FUN_004585a0(void)

{
#pragma pack(push, 1)
  struct {
    char * s8;
    char * s7;
    char * s6;
    char * s5;
    char * s4;
    char * s3;
    int sel;
    char * s2;
    char * s1;
    int valid;
    int result;
  } _f;
#pragma pack(pop)

  _f.result = 0;
  _f.valid = 1;
  switch(DAT_00717610) {
  case 0:
    if ((DAT_00645d02 != 5) && (DAT_00645d02 != 7)) {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    if (DAT_00645d02 == 6) {
      FUN_00462e60(2);
    }
    else {
      FUN_0045ebd0();
    }
    return;
  case 2:
    if (DAT_00645d02 == 6) {
      FUN_00462e60(1);
    }
    else {
      if (DAT_006dc7e0 == DAT_0069c994) {
        if (FUN_004655a0(DAT_0069c994,DAT_0069c998) != 0) {
          FUN_0045f220();
        }
        else {
        }
      }
      else {
        LoadStringA(DAT_006f7348,0x1a1e,&DAT_006e8a00,0xff);
        _f.s1 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x1a1d,&DAT_006dace0,0xff);
        _f.s2 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,_f.s2,_f.s1,0);
      }
    }
    return;
  case 3:
    FUN_0042cbf0();
    if (DAT_00645d02 == 0) {
      FUN_00453950();
    }
    else if (DAT_00645d02 == 5) {
      FUN_005135d0((int)DAT_006dc7e0,DAT_0069c998,0);
    }
    else if (DAT_00645d02 == 7) {
      FUN_00467da0();
    }
    else if (DAT_00645d02 == 6) {
      FUN_00477b50();
    }
    else {
      FUN_00480000((int)DAT_00645d02);
    }
    return;
  case 4:
    _f.result = FUN_00459df0(DAT_0069c998);
    sprintf((char *)&DAT_00690a10 + 0x47e,&DAT_007178e8,
            (int)*(short *)(&DAT_006b47f6 + (DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90)));
    break;
  default:
    _f.sel = (DAT_006e8ef0 == '\n') ? *(int *)(&DAT_006e574c + DAT_00715090 * 0x40)
                                     : *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    if (_f.sel >= 100) {
      FUN_0042cbf0();
      FUN_00450ad0();
      return;
    }
  }
  if (((DAT_00717610 != 0x14) && (_f.result == 0)) && (DAT_006dc7e0 == DAT_0069c994)) {
    _f.valid = FUN_004655a0(DAT_0069c994,DAT_0069c998);
  }
  if (((DAT_006dc7e0 == DAT_0069c994) || (DAT_00717610 < 5)) && (_f.valid != 0)) {
    switch(DAT_00717610) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
      DAT_0069c99c = DAT_00717610 + 6;
      FUN_0045a3c0();
      break;
    case 0xd:
      FUN_00465780(2);
      break;
    case 0xe:
      if (DAT_00645d02 == 5) {
        LoadStringA(DAT_006f7348,0x1aff,&DAT_006e8a00,0xff);
        _f.s3 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x2395,&DAT_006dace0,0xff);
        _f.s4 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,_f.s4,_f.s3,0);
      }
      else if (DAT_00645d02 == 7) {
        LoadStringA(DAT_006f7348,0x1aff,&DAT_006e8a00,0xff);
        _f.s5 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x26ff,&DAT_006dace0,0xff);
        _f.s6 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c,_f.s6,_f.s5,0);
      }
      else {
        if (FUN_004c1760((int)DAT_006dc7e0,0x32) == 1) {
          DAT_006909d8 = 0;
          FUN_0045d3f0();
        }
      }
      break;
    case 0xf:
      FUN_00464f30(2);
      break;
    case 0x10:
      FUN_0046d620();
      break;
    }
  }
  else if (DAT_006dc7e0 != DAT_0069c994) {
    LoadStringA(DAT_006f7348,0x1a20,&DAT_006e8a00,0xff);
    _f.s7 = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1a1f,&DAT_006dace0,0xff);
    _f.s8 = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,_f.s8,_f.s7,0);
    DAT_00717610 = 9999;
  }
  if (_f.valid == 0) {
    FUN_00450770();
  }
  if (_f.result == 1) {
    FUN_00453a20();
    FUN_0044ea90(0);
  }
}
