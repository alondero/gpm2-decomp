// MATCH: exact
// Oracle function at virtual address 0x004118c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned char DAT_006dc700;
extern int DAT_007153f4;
extern int DAT_007153f8;
int FUN_00411980(void);
int FUN_004119b0(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050ab10(void);

void FUN_004118c0(int param_1)

{
  undefined1 local_4[2];
  
  if ((DAT_0057b2ee == 2) && (DAT_0057b2ea >= 2)) {
    local_4[0] = (undefined1)DAT_0057b2e6;
    local_4[1] = (undefined1)param_1;
    FUN_00506c40(0x83,0,0xfc,0,&local_4[0],2);
  }
  else {
    FUN_00506c40(0x13,0,0xfe,0,&DAT_006dc700,1);
  }
  FUN_00509e50(0x7f02);
  FUN_0050ab10();
  if (param_1 != 0) {
    DAT_007153f4 = FUN_00411980;
  }
  else {
    DAT_007153f4 = FUN_004119b0;
  }
  DAT_007153f8 = SetTimer((HWND)0x0,0,6000,DAT_007153f4);
}
