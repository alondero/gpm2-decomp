// MATCH: exact
// Oracle function at virtual address 0x00449010. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f9c;
extern int DAT_006973c0;
extern unsigned char DAT_0069c8b0;
extern int (*DAT_0069c8bc)(char,char);
extern unsigned char DAT_0069c8cd;
extern unsigned char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned char DAT_006dfb10;
extern unsigned int DAT_006e572c;
extern unsigned char DAT_006e574c;
extern char DAT_006e8ef0;
extern unsigned int DAT_0071508c;
extern int DAT_00715090;
extern unsigned int DAT_00715094;
extern unsigned char DAT_00716850;
extern int DAT_00717610;
int FUN_00406e20(int param_1);
int FUN_004074b0(void);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_00448da0(void);
int FUN_0044d6a0(int a1, int a2, int a3, int a4);

void FUN_00449010(void)

{
#pragma pack(push, 1)
  struct {
    uint local_20;
    int bVar4;
    uint local_18;
    int bVar3;
    int bVar2;
    int bVar1;
    int local_8;
  } _f;
#pragma pack(pop)
  
  if (DAT_006e8ef0 == '\n') {
    _f.bVar1 = DAT_00715094 == 1;
  }
  else if (DAT_006973c0 == 1) {
    _f.bVar1 = true;
  }
  else {
    _f.bVar1 = false;
  }
  if (_f.bVar1) {
    DAT_00715090 = FUN_004074b0();
    if (DAT_00715090 < (int)(uint)*(ushort *)(&DAT_00716850 + (uint)DAT_0069c990 * 2)) {
      if (DAT_006e8ef0 == '\n') {
        DAT_0069c93e = (&DAT_006e574c)[DAT_00715090 * 0x40];
      }
      else {
        DAT_0069c93e = (&DAT_00692f9c)[DAT_00717610 * 0x40];
      }
      if (DAT_006e8ef0 == '\n') {
        _f.bVar2 = DAT_00715094 == 5;
      }
      else if (DAT_006973c0 == 5) {
        _f.bVar2 = true;
      }
      else {
        _f.bVar2 = false;
      }
      if (_f.bVar2) {
        DAT_0069c8b0 = '\x01';
      }
    }
    else {
      DAT_0069c93e = 0xff;
      if (DAT_0069c8b0 != '\0') {
        _f.local_8 = 1;
      }
    }
  }
  else {
    if (DAT_006e8ef0 == '\n') {
      _f.bVar3 = DAT_00715094 == 3;
    }
    else if (DAT_006973c0 == 3) {
      _f.bVar3 = true;
    }
    else {
      _f.bVar3 = false;
    }
    if (_f.bVar3) {
      DAT_0069c93e = 0xff;
    }
  }
  if (DAT_006e8ef0 == '\n') {
    _f.local_18 = DAT_0071508c & 4;
  }
  else {
    _f.local_18 = DAT_00690a00 & 4;
  }
  if (_f.local_18 != 0) {
    DAT_0069c8b0 = '\x01';
  }
  if (DAT_006e8ef0 == '\n') {
    _f.bVar4 = DAT_00715094 == 4;
  }
  else if (DAT_006973c0 == 4) {
    _f.bVar4 = true;
  }
  else {
    _f.bVar4 = false;
  }
  if ((_f.bVar4) && (DAT_0069c8b0 != '\0')) {
    _f.local_8 = 1;
  }
  FUN_00448da0();
  FUN_0044d6a0(DAT_0069c944,DAT_0069c946,DAT_006e572c - (uint)DAT_0069c944,
               (uint)*(ushort *)(&DAT_00716850 + (uint)DAT_0069c990 * 2) << 4);
  if (DAT_006e8ef0 == '\n') {
    _f.local_20 = DAT_0071508c & 4;
  }
  else {
    _f.local_20 = DAT_00690a00 & 4;
  }
  if ((_f.local_20 == 0) && (_f.local_8 == 1)) {
    FUN_00406e20(0);
    if (DAT_0069c8cd != '\0') {
      FUN_004097f0(0x16,DAT_0069c944,DAT_0069c946 - 0x1c,0x20,0x20,&DAT_006dfb10);
      FUN_0044d6a0(DAT_0069c944,DAT_0069c946 - 0x1c,0x20,0x20);
    }
    (*DAT_0069c8bc)(DAT_0069c93e,DAT_0069c990);
  }
}
