// MATCH: exact
// Oracle function at virtual address 0x004dee50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006adb1e;
extern int DAT_006dc704;
extern int DAT_0071760c;
extern unsigned char DAT_0071a8e8;
extern unsigned char DAT_0071a8ec;
extern unsigned char DAT_0071a8f0;
extern unsigned char DAT_0071a8f4;
extern char s_achieve_edy_0071a8d0[];
extern char s_ptspos_edy_0071a8dc[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_004def90(void);
int FUN_004df680(void);

void FUN_004dee50(void)

{
  FUN_00403340(s_achieve_edy_0071a8d0,DAT_006dc704,0x5280);
  FUN_00403340(s_ptspos_edy_0071a8dc,DAT_006dc704 + 0x5280,0x2940);
  DAT_0069c994 = DAT_006adb1e - 1;
  if (DAT_00645d02 == 10) {
    DAT_0069c994 = DAT_0069c994 + 1;
  }
  FUN_0044e0e0(FUN_004def90,FUN_004df680,FUN_00407550);
  FUN_0044e240(0,&DAT_0071a8e8,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044e240(0,&DAT_0071a8ec,0x23a,0x167,0,0x67,0,7,0);
  if (1 < DAT_006adb1e) {
    FUN_0044e240(0,&DAT_0071a8f0,500,0x199,0,0x4027,0,5,0);
    FUN_0044e240(0,&DAT_0071a8f4,0x1ae,0x199,0,0x4025,0,3,0);
    FUN_0044fe20(DAT_0071760c + -2,0);
  }
  FUN_0044ead0(0);
}
