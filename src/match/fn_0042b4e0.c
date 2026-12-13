// MATCH: exact
// Oracle function at virtual address 0x0042b4e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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

extern unsigned char DAT_006b4700;
extern unsigned short DAT_006b470e;
extern unsigned char DAT_006b4748;
extern unsigned short DAT_006b4754;
extern unsigned char DAT_006b4756;
extern unsigned char DAT_006b4757;
extern unsigned int _DAT_00716122;
extern unsigned int _DAT_00716126;
extern unsigned int _DAT_0071612a;
extern unsigned int _DAT_0071612e;
extern char s_main3_pcx_007162d0[];
extern char s_scr_cfg_scg_007162dc[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00411cd0(void);
int FUN_0042bf40(void);
int FUN_00445380(int param_1);
undefined4 FUN_004b3460(void);
int FUN_00518b30(void);
int strcpy();


void FUN_0042b4e0(void)

{
  int local_30;
  undefined4 local_2c [10];
  
  local_30 = 0;
  local_2c[0] = 0;
  local_2c[1] = 1;
  local_2c[2] = 2;
  local_2c[3] = 0xd;
  local_2c[4] = 0xe;
  local_2c[5] = 0xf;
  local_2c[6] = 0x1a;
  local_2c[7] = 0x1d;
  local_2c[8] = 0x23;
  local_2c[9] = 0x29;
  FUN_00411cd0();
  FUN_00518b30();
  FUN_004b3460();
  strcpy(&DAT_006b4700,s_main3_pcx_007162d0);
  DAT_006b470e = 0;
  DAT_006b4754 = 0;
  DAT_006b4756 = 0x3f;
  DAT_006b4754 = DAT_006b4754 & 0xfff7;
  DAT_006b4754 = DAT_006b4754 | 1;
  DAT_006b4754 = DAT_006b4754 & 0xfffd;
  DAT_006b4754 = DAT_006b4754 | 0x100;
  _DAT_00716122 = 0xffffffff;
  _DAT_00716126 = 0xffffffff;
  _DAT_0071612a = 0xffffffff;
  _DAT_0071612e = 0xffffffff;
  FUN_00445380(0);
  FUN_0042bf40();
  for (local_30 = 0; local_30 < 0xc; local_30 = local_30 + 1) {
    (&DAT_006b4748)[local_30] = 0xfa;
  }
  for (local_30 = 0; local_30 < 10; local_30 = local_30 + 1) {
    (&DAT_006b4748)[local_30] = *(undefined1 *)(local_2c + local_30);
  }
  DAT_006b4757 = 1;
  FUN_00403340(s_scr_cfg_scg_007162dc,&DAT_006b4700,0x76);
}
