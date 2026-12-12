// MATCH: exact
// Oracle function at virtual address 0x00477ea0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_006be738;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_00717e88;
extern char DAT_00717e8c;
extern char DAT_00717e90;
extern char DAT_00717e94;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
int FUN_00477fe0(void);
int FUN_00478620(void);

void FUN_00477ea0(void)

{
  int local_c;
  int local_8;
  
  local_8 = 0x69;
  DAT_006dc704 = DAT_006be738;
  DAT_0069c994 = (int)DAT_006dc7e0;
  FUN_0044e0e0(FUN_00477fe0,FUN_00478620,FUN_0040bd00);
  FUN_0044e240(0,&DAT_00717e88,0x23a,0x199,2,0x400d,0,0xb,0);
  FUN_0044e240(0x3c,&DAT_00717e8c,0x11b,0x1ab,1,0,0,0x57,0x8000);
  FUN_0044e240(0x3c,&DAT_00717e90,0x193,0x1ab,1,0,0,0x57,0x8000);
  FUN_0044e240(0x3c,&DAT_00717e94,0x20b,0x1ab,1,0,0,0x57,0x8000);
  for (local_c = 0; local_c < 9; local_c = local_c + 1) {
    FUN_0044e240(0,(&PTR_s_Active_Suspension_0071e6f8)[local_c],0x28,local_8,4,local_c + 0x31,0,0,0)
    ;
    local_8 = local_8 + 0x20;
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
