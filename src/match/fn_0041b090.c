// MATCH: exact
// Oracle function at virtual address 0x0041b090. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int DAT_006b741c;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715d84;
extern char DAT_00715d88;
extern char DAT_00715d8c;
extern char DAT_00715d90;
extern char DAT_00715d94;
extern char DAT_00715d98;
extern char DAT_00715d9c;
extern char DAT_00715da0;
extern char DAT_00715da4;
extern char DAT_00715da8;
extern char DAT_00715dac;
extern char DAT_00715db0;
extern char DAT_00715db4;
extern char DAT_00715db8;
extern char DAT_00715dbc;
extern char DAT_00715dc0;
extern char DAT_00715dc4;
extern int DAT_0071760c;
int FUN_0040bd00(void);
int FUN_0041b640(void);
int FUN_0041b680(void);
int FUN_0041c8d0(void);
int FUN_0041e2a0(void);
int FUN_0041e790(undefined4 param_1,int param_2,int param_3);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0041b090(void)

{
  int local_a0;
  char local_9c [152];
  
  local_a0 = 0;
  FUN_0041e2a0();
  switch(DAT_006e9328) {
  case '\x04':
    DAT_006e8b04 = FUN_00441650((int)DAT_006dc7e0);
    break;
  case '\x05':
    DAT_006e8b04 = FUN_004416b0((int)DAT_006dc7e0);
    break;
  case '\x06':
    DAT_006e8b04 = FUN_00441710((int)DAT_006dc7e0);
    break;
  case '\a':
    DAT_006e8b04 = FUN_00441770((int)DAT_006dc7e0);
    break;
  }
  FUN_0041e790((int)DAT_006e9328,DAT_006e8b04,1);
  FUN_0044e0e0(FUN_0041b680,FUN_0041c8d0,FUN_0040bd00);
  for (; local_a0 < 5; local_a0 = local_a0 + 1) {
    switch(DAT_006e9328) {
    case '\x04':
      sprintf(local_9c,&DAT_00715d84,
              *(undefined4 *)(&DAT_006b3d56 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
      FUN_0046f600(0xe1,local_a0 * 0x14 + 0x110,0x11b,local_a0 * 0x14 + 0x11e,
                   local_a0 * 0x14 + 0x112,6,local_9c,0x80);
      break;
    case '\x05':
      sprintf(local_9c,&DAT_00715d88,
              *(undefined4 *)(&DAT_006ac506 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
      FUN_0046f600(0xe1,local_a0 * 0x14 + 0x110,0x11b,local_a0 * 0x14 + 0x11e,
                   local_a0 * 0x14 + 0x112,6,local_9c,0x80);
      break;
    case '\x06':
      sprintf(local_9c,&DAT_00715d8c,
              *(undefined4 *)(&DAT_006ad176 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4c));
      FUN_0046f600(0xe1,local_a0 * 0x14 + 0x110,0x11b,local_a0 * 0x14 + 0x11e,
                   local_a0 * 0x14 + 0x112,6,local_9c,0x80);
      break;
    case '\a':
      sprintf(local_9c,&DAT_00715d90,
              *(undefined4 *)(&DAT_0069d268 + (4 - local_a0) * 4 + DAT_006e8b04 * 0x4e));
      FUN_0046f600(0xe1,local_a0 * 0x14 + 0x110,0x11b,local_a0 * 0x14 + 0x11e,
                   local_a0 * 0x14 + 0x112,6,local_9c,0x80);
      break;
    }
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_0044e240(0,&DAT_00715d94,0xb3,0x10e,1,0,0,0,8);
  FUN_0044e240(0,&DAT_00715d98,0xb3,0x122,1,0,0,0,8);
  FUN_0044e240(0,&DAT_00715d9c,0xb3,0x136,1,0,0,0,8);
  FUN_0044e240(0,&DAT_00715da0,0xb3,0x14a,1,0,0,0,8);
  FUN_0044e240(0,&DAT_00715da4,0xb3,0x15e,1,0,0,0,8);
  FUN_0044e240(0,&DAT_00715da8,0x6b,0x10e,1,0,0,0,0x10);
  FUN_0044e240(0,&DAT_00715dac,0x6b,0x122,1,0,0,0,0x10);
  FUN_0044e240(0,&DAT_00715db0,0x6b,0x136,1,0,0,0,0x10);
  FUN_0044e240(0,&DAT_00715db4,0x6b,0x14a,1,0,0,0,0x10);
  FUN_0044e240(0,&DAT_00715db8,0x6b,0x15e,1,0,0,0,0x10);
  FUN_0044e240(0,&DAT_00715dbc,0x23a,0x199,2,0x400d,0,5,0);
  FUN_0044e240(0,&DAT_00715dc0,0x23a,0x167,2,0x401b,0,9,0);
  FUN_0044e240(0,&DAT_00715dc4,0xe6,100,2,0,1,7,0);
  DAT_006b741c = FUN_0041b640;
  if (DAT_00645d02 != 10) {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
}
