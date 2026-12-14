// MATCH: exact
// Oracle function at virtual address 0x0048b2a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0054e7fa;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_0057b3cc;
extern unsigned char DAT_0066d254;
extern unsigned int DAT_0066e53c;
extern unsigned char DAT_00718760;
extern unsigned char DAT_0071b344;
int FUN_0048b350(void);
int FUN_00509060(undefined1 param_1,int param_2);

void FUN_0048b2a0(void)

{
  byte local_4;
  
  local_4 = DAT_0071b344;
  if (DAT_00718760 != 0) {
  }
  else {
    if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
      DAT_0066d254++;
      if ((7 < DAT_0066d254) && (DAT_0054e7fa != 0)) {
        DAT_0066d254 = 0;
        DAT_0057b3cc = 0;
        FUN_00509060(1,0);
      }
    }
    DAT_00718760 = 1;
    if (DAT_0066e53c != 0) {
      FUN_0048b350();
    }
    DAT_00718760 = 0;
  }
}
