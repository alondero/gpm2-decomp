// MATCH: exact
// Oracle function at virtual address 0x004a7e80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b47fa;
extern char s_cars_carovr_d_pcx_00718ba8[];
extern char s_cars_scars_d_pcx_00718bbc[];
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00479d40(undefined4 param_1,undefined4 param_2,int param_3);
int sprintf();

void FUN_004a7e80(int param_1,int param_2,int param_3,uint param_4)

{
  char local_38 [52];
  
  if (param_4 != 0) {
    param_4 = 0x7fff;
  }
  sprintf(local_38,s_cars_carovr_d_pcx_00718ba8,(uint)(byte)(&DAT_0069eb33)[param_1 * 0xe78]);
  if (param_3 == 0) {
    FUN_00411d80(local_38,0x34);
  }
  else if (param_3 == 1) {
    FUN_00411d80(local_38,0x35);
  }
  else if (param_3 == 2) {
    FUN_00411d80(local_38,0x74);
  }
  if (((param_4 & 2) != 0) &&
     (*(short *)(&DAT_006b47fa + param_2 * 0x90 + param_1 * 0x1b0) < (short)(ushort)DAT_006adb1e)) {
    sprintf(local_38,s_cars_scars_d_pcx_00718bbc,(uint)(byte)(&DAT_0069eb33)[param_1 * 0xe78]);
    if (param_3 == 0) {
      FUN_00411d80(local_38,0x34);
    }
    else if (param_3 == 1) {
      FUN_00411d80(local_38,0x35);
    }
    else if (param_3 == 2) {
      FUN_00411d80(local_38,0x74);
    }
  }
  if ((param_4 & 1) != 0) {
    FUN_00479d40(param_1,param_3,0);
  }
}
