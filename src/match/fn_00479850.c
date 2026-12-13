// MATCH: exact
// Oracle function at virtual address 0x00479850. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069eb33;
extern unsigned char DAT_006ba644;
extern short DAT_006dc7e0;
extern unsigned int DAT_00715078;
extern char s_cars_carovr_d_pcx_007184c0[];
extern char s_cars_suitcl_d_pcx_007184d4[];
extern char s_spondeal_pcx_007184b0[];
int FUN_00409c40(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0047a060(int param_1,int param_2,int param_3,uint param_4,int param_5);
int FUN_0047b0f0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int sprintf();

void FUN_00479850(void)

{
  int local_d0;
  char local_cc [200];
  
  if ((DAT_006ba644 != '\0') && (0x61 <= DAT_00715078) && (DAT_00715078 <= 0x7a)) {
    local_d0 = 0;
    FUN_00411d80(s_spondeal_pcx_007184b0,0x34);
    sprintf(local_cc,s_cars_carovr_d_pcx_007184c0,(uint)(byte)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78])
    ;
    FUN_00411d80(local_cc,0x34);
    sprintf(local_cc,s_cars_suitcl_d_pcx_007184d4,(uint)(byte)(&DAT_0069eb33)[DAT_006dc7e0 * 0xe78])
    ;
    FUN_00411d80(local_cc,0x74);
    for (; local_d0 < 0x16; local_d0 = local_d0 + 1) {
      FUN_0047b0f0(DAT_00715078 - 0x61,(int)DAT_006dc7e0,local_d0,20000,2);
      FUN_0047a060(0,0,local_d0,0xffffffff,1);
    }
  }
  else {
    FUN_00409c40(DAT_00715078);
  }
  DAT_00715078 = 0;
}
