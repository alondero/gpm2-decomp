// MATCH: exact
// Oracle function at virtual address 0x004f17c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005b0224;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8b10;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ef350();
int FUN_004f1c60(unsigned char param_1);
int FUN_004f2e30(undefined4 param_1);
int sprintf();

void FUN_004f17c0(void)

{
#pragma pack(push, 1)
  struct {
    int cc;
    int ss;
    int local_ac;
    int ff;
    int vv;
    char local_a0;
    unsigned char _pad1[3];
    char local_9c [152];
  } _f;
#pragma pack(pop)
  
  _f.local_a0 = 0;
  switch (DAT_00717610) {
  case 0:
    if (DAT_00645d02 == 10) {
    }
    else {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    if ((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == '\x05') {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      _f.vv = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x22f7,&DAT_006dace0,0xff);
      _f.ff = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.ff,_f.vv,0);
      break;
    }
    if (DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else {
      FUN_004ef350();
    }
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      _f.local_ac = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      _f.local_ac = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (_f.local_ac < 100) {
      DAT_0069c998 = DAT_00717610 + -2;
      DAT_005b0224 = FUN_004f1c60(DAT_0069c998);
      if (DAT_005b0224 > 4) {
        LoadStringA(DAT_006f7348,0x22f6,&DAT_006dace0,0xff);
        _f.ss = (int)&DAT_006dace0;
        sprintf(_f.local_9c,_f.ss,&DAT_006e8b10 + DAT_0069c998 * 0x24);
        LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
        _f.cc = (int)&DAT_006e8a00;
        FUN_0044d760(DAT_006e932c,_f.local_9c,_f.cc,0);
      }
      else {
        FUN_0044ead0(0);
        FUN_004f2e30(2);
      }
    }
    else {
      FUN_00450ad0();
    }
    break;
  }
}
