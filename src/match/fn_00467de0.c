// MATCH: exact
// Oracle function at virtual address 0x00467de0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00589fdc;
extern short DAT_00645d02;
extern unsigned char DAT_00681190;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
int FUN_00453c40(void);
int FUN_00453db0(void);
int FUN_00457140(void);
int FUN_004572b0(void);
int FUN_00458c60(void);
int FUN_00465780(int param_1);
int FUN_0046a170(void);
int FUN_0046a260(void);
int FUN_004f9d10(void);
int FUN_004f9db0(int param_1);
int FUN_004fccf0();

void FUN_00467de0(void)

{
#pragma pack(push, 1)
  struct {
    int local_18;
    int local_14;
    char * text;
    char * caption;
    int local_8;
  } _f;
#pragma pack(pop)
  
  if (DAT_00717610 == 0) {
    FUN_00409dc0(0);
  }
  else if (DAT_00645d02 == 7) {
    if (DAT_006e8ef0 == '\n') {
      _f.local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      _f.local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    DAT_00681190 = _f.local_8 == 4;
    switch(DAT_00717610) {
    case 1:
      LoadStringA(DAT_006f7348,0x2733,&DAT_006e8a00,0xff);
      _f.caption = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x3b72,&DAT_006dace0,0xff);
      _f.text = &DAT_006dace0;
      if (FUN_0044d760(DAT_006e932c,_f.text,_f.caption,1) == 1) {
        FUN_004fccf0();
      }
      break;
    case 2:
      FUN_004f9d10();
      break;
    case 3:
      if (DAT_006e8ef0 == '\n') {
        _f.local_14 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        _f.local_14 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if (_f.local_14 == 4) {
        FUN_00465780(3);
      }
      else {
        FUN_00465780(4);
      }
      break;
    case 4:
      DAT_00589fdc = 0;
      DAT_0069c994 = (int)DAT_006dc7e0;
      FUN_0046a170();
      break;
    case 5:
      DAT_0069c994 = (int)DAT_006dc7e0;
      FUN_00458c60();
      break;
    case 6:
      DAT_0069c994 = (int)DAT_006dc7e0;
      FUN_00457140();
      break;
    case 7:
      DAT_0069c994 = (int)DAT_006dc7e0;
      FUN_00453c40();
      break;
    case 8:
      DAT_0069c998 = FUN_004f9db0(DAT_0069c998);
      FUN_0044ead0(0);
      break;
    }
  }
  else {
    if (DAT_006e8ef0 == '\n') {
      _f.local_18 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      _f.local_18 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    switch(_f.local_18) {
    case 3:
      FUN_00453db0();
      break;
    case 2:
      FUN_004572b0();
      break;
    case 4:
      FUN_0046a260();
      break;
    }
  }
}
