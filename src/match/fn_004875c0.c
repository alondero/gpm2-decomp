// MATCH: partial (masked 99.4%, 1 differ)
// Oracle function at virtual address 0x004875c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT22(a, b) (((unsigned int)(short)(a) << 16) | (unsigned short)(b))
#define b (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((short)((unsigned int)(x) >> ((n) * 8)))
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
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638cf4;
extern short DAT_0064745c;
extern unsigned int DAT_0065123c;
extern char DAT_0066d254;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern unsigned int _DAT_0066d3b8;
int FUN_00407790(undefined4 param_1,undefined4 param_2);
int FUN_004823f0(undefined4 param_1,int param_2);
int FUN_0048b2a0(void);
int FUN_0049de50(void);
int FUN_0050b040(int param_1);
int FUN_0051eff0(void);
int FUN_0051f690(void);


void FUN_004875c0(void)

{
  _DAT_0066d3b8 = 0;
  DAT_00638cf4 = 1;
  if (((&DAT_0057b2ee)[0] != 0) && (DAT_0057b2e6 != 0)) {
  }
  else {
    if (DAT_0066dc37 == '\x05') {
      FUN_0049de50();
      if (DAT_0067db2b == '\0') {
        FUN_0051f690();
        FUN_0051eff0();
        DAT_0064745c = 0xffff;
        DAT_0065123c = 0;
      }
    }
    if ((DAT_0066dc37 == '\x04') && ((&DAT_0067db2b)[0] == '\0')) {
      DAT_0065123c = 0;
      FUN_0051eff0();
    }
    if ((DAT_0066dc37 == '\x02') && (DAT_0067db2b == '\0')) {
      DAT_0065123c = 0;
    }
    DAT_0066d254 = 0;
  }
  FUN_0050b040(1);
  DAT_0066e508 = DAT_0066e508 | 0x100;
  DAT_0066e508 = DAT_0066e508 | 0x200;
  if ((DAT_0057b2ee != 0) && ((DAT_0066e508 & 8) == 0)) {
    if (DAT_0057b2e6 == 0) {
      if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
        FUN_00407790((void *)FUN_0048b2a0,4);
      }
      else {
        FUN_00407790((void *)FUN_0048b2a0,5);
      }
    }
  }
  else {
    FUN_00407790((void *)FUN_0048b2a0,10);
  }
  FUN_004823f0(0,1);
}
