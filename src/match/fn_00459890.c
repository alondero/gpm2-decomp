// MATCH: exact
// Oracle function at virtual address 0x00459890. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b3d28;
extern char DAT_006b4794;
extern char DAT_006b47dc;
extern char DAT_006b47f4;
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
int FUN_00450ad0(void);
int FUN_00453950();
int FUN_00459650(unsigned int param_1,int param_2);
undefined4 FUN_00459df0(int param_1);
int FUN_00459eb0(int param_1,int param_2);
int FUN_0045a1d0(unsigned int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0045ebd0(void);
int FUN_0045f220(void);
int FUN_00462e60(char param_1);
int FUN_004655a0(int param_1,int param_2);
int FUN_00467da0();
int FUN_00477b50(void);
int FUN_00480000(int param_1);
int FUN_0049d370(int param_1);
int FUN_005135d0(int a1, int a2, int a3);
int FUN_00532960(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_005329d0(int param_1,int param_2,int param_3,uint param_4,uint param_5);

void FUN_00459890(void)

{
#pragma pack(push, 1)
  struct {
    undefined4 local_30;
    int local_2c;
    undefined4 local_28;
    char * text2;
    char * caption2;
    int local_1c;
    char * text;
    char * caption;
    int row;
    int iVar2;
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_8 = 0;
  _f.iVar2 = 0;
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
    else if (DAT_006dc7e0 == DAT_0069c994) {
      if (FUN_004655a0(DAT_0069c994,DAT_0069c998) != 0) {
        FUN_0045f220();
      }
      else {
      }
    }
    else {
      LoadStringA(DAT_006f7348,0x1a1e,&DAT_006e8a00,0xff);
      _f.caption = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1a1d,&DAT_006dace0,0xff);
      _f.text = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.text,_f.caption,0);
    }
    break;
  case 3:
    if (DAT_00645d02 == 0) {
      FUN_00453950();
    }
    else if (DAT_00645d02 == 5) {
      FUN_00532960(0,DAT_0069c994 * 3 + DAT_0069c998,9,
                   *(undefined2 *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0),0);
      FUN_005135d0((int)DAT_006dc7e0,DAT_0069c998,0);
    }
    else if (DAT_00645d02 == 6) {
      FUN_00477b50();
    }
    else if (DAT_00645d02 == 7) {
      FUN_00467da0();
    }
    else {
      FUN_00480000((int)DAT_00645d02);
    }
    break;
  case 4:
    _f.local_8 = FUN_00459df0(DAT_0069c998);
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      _f.local_1c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      _f.local_1c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (_f.local_1c >= 100) {
      FUN_00450ad0();
      return;
    }
    else {
    if (DAT_006dc7e0 != DAT_0069c994) {
      LoadStringA(DAT_006f7348,0x19d7,&DAT_006e8a00,0xff);
      _f.caption2 = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1a04,&DAT_006dace0,0xff);
      _f.text2 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.text2,_f.caption2,0);
    }
    else {
      if (FUN_004655a0(DAT_0069c994,DAT_0069c998) != 0) {
        DAT_006b3d28 = 1;
        if (DAT_006e8ef0 == '\n') {
          _f.local_28 = *(undefined4 *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          _f.local_28 = *(undefined4 *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (FUN_0049d370(_f.local_28) != 0) {
          (&DAT_006b47dc)[DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0] = 0;
        }
        if (DAT_006e8ef0 == '\n') {
          _f.local_2c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          _f.local_2c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        *(ushort *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) =
             *(ushort *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) ^
             (1 << _f.local_2c);
        *(undefined2 *)(&DAT_006b47f4 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) =
             FUN_00459eb0(DAT_0069c994,DAT_0069c998);
        if (DAT_006e8ef0 == '\n') {
          _f.local_30 = *(undefined4 *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          _f.local_30 = *(undefined4 *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        FUN_00459650(_f.local_30,1);
        FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0xf,0x31,1);
      }
      if ((DAT_0057b2ee != 0) && (DAT_00645d02 == 0)) {
        _f.row = DAT_0069c994 * 3 + DAT_0069c998;
        _f.iVar2 = *(undefined2 *)(&DAT_006b4794 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
        FUN_005329d0(0,_f.row,0xca,_f.iVar2,0);
      }
    }
    }
    break;
  }
  if (_f.local_8 == 1) {
    FUN_0044ead0(0);
  }
}
