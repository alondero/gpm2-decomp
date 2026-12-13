// MATCH: exact
// Oracle function at virtual address 0x004438b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006973d8;
extern unsigned char DAT_006973d9;
extern unsigned char DAT_006973f0;
extern unsigned int DAT_0069c8fc;
extern unsigned short DAT_0069cf0e;
extern unsigned int DAT_006dc704;
extern int DAT_006e8ed0;
extern unsigned char DAT_007171f8;
extern unsigned char DAT_007171fc;
extern char s_contcanc_edy_007171e8[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_00443a50(void);
int FUN_00443cb0(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);

void FUN_004438b0(void)

{
  int local_8;
  
  local_8 = 0;
  DAT_006dc704 = DAT_006e8ed0 + 0x400;
  FUN_00403340(s_contcanc_edy_007171e8,DAT_006dc704,0x2940);
  DAT_0069c8fc = 0;
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    *(int *)(&DAT_006973f0 + local_8 * 4) = (int)(short)(&DAT_0069cf0e)[local_8];
  }
  DAT_006973d9 = (&DAT_006973f0)[DAT_0069c8fc * 4];
  DAT_006973d8 = DAT_006973d9;
  FUN_0044e0e0(FUN_00443a50,FUN_00443cb0,FUN_00407550);
  FUN_0044e240(0,&DAT_007171f8,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044e240(0,&DAT_007171fc,500,0x199,0,0x401b,0,3,0);
  for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
    FUN_0044e800(0,(local_8 % 5) * 0x51 + 0x19,(local_8 / 5 & 3U) * 100 + 0x2a,0x4e,0x69);
  }
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    FUN_0044e800(1,0x1d1,local_8 * 0x10 + 0x75,0x96,0x10);
  }
  FUN_0044ead0(0);
}
