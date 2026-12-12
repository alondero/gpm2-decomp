// MATCH: exact
// Oracle function at virtual address 0x0044e120. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006909fc;
extern unsigned int DAT_00690a00;
extern unsigned char DAT_00690a04;
extern unsigned int DAT_00690a08;
extern unsigned int DAT_00692f6c;
extern unsigned int DAT_00695ef0;
extern unsigned int DAT_00695f00;
extern unsigned int DAT_00695f04;
extern unsigned int DAT_00695f08;
extern unsigned int DAT_00695f10;
extern unsigned int DAT_00695f14;
extern unsigned int DAT_00695f18;
extern unsigned int DAT_006973c0;
extern unsigned int DAT_006b741c;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8eec;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_00717608;
extern unsigned int DAT_0071760c;
extern unsigned int DAT_00717610;
extern unsigned int _DAT_00692f70;
extern unsigned int _DAT_00692f74;
extern unsigned int _DAT_00692f78;
extern unsigned int _DAT_00692f7c;
extern unsigned int _DAT_00692f80;
extern unsigned int _DAT_00692fac;
int FUN_00407550(void);
int FUN_00407920(void);
int FUN_00451550(void);


void FUN_0044e120(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  DAT_00717608 = 1;
  FUN_00451550();
  DAT_00690a04 = 0;
  DAT_0071760c = 1;
  DAT_00690a00 = 0;
  DAT_006973c0 = 0;
  DAT_00717610 = 9999;
  DAT_00695f00 = param_1;
  DAT_00695f04 = param_2;
  DAT_00695f08 = param_3;
  DAT_006909fc = FUN_00407550;
  DAT_006e8eec = 0;
  DAT_006be744 = 0;
  DAT_00695f14 = 0;
  DAT_00695f10 = 0;
  DAT_00695f18 = 0;
  DAT_00690a08 = 0x280;
  DAT_00695ef0 = 0x1cb;
  _DAT_00692f70 = 4;
  _DAT_00692f74 = 10;
  _DAT_00692f78 = 0;
  _DAT_00692f7c = 0xe5;
  _DAT_00692f80 = 0x13;
  _DAT_00692fac = 0;
  DAT_00692f6c = DAT_006dc704;
  if (param_4 != 0) {
    FUN_00407920();
  }
  DAT_006b741c = 0;
  DAT_006e8ef0 = 0xb;
}
