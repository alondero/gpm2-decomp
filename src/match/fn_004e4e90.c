// MATCH: exact
// Oracle function at virtual address 0x004e4e90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_005beb80;
extern short DAT_00645d02;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern char DAT_007153fc;
extern int DAT_0071760c;
extern char DAT_0071aba8;
extern char DAT_0071abac;
extern char s_cfghots_edy_0071ab9c[];
extern char s_contcanc_edy_0071ab8c[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004b3d40(int param_1);
int FUN_004e4fb0(void);
int FUN_004e5220(void);
int FUN_004e5490(void);

void FUN_004e4e90(void)

{
  if (DAT_00645d02 != 0) {
    DAT_006dc704 = DAT_006e8ed0;
    FUN_004b3d40((int)DAT_006dc7e0);
    FUN_00403340(s_contcanc_edy_0071ab8c,DAT_006dc704,0x14a0);
  }
  FUN_00403460(s_cfghots_edy_0071ab9c,DAT_006dc704 + 0x14a0,0x14a0,2);
  FUN_004e5490();
  FUN_0044e0e0((void *)FUN_004e4fb0,(void *)FUN_004e5220,(void *)FUN_00407550);
  FUN_0044e240(0,&DAT_0071aba8,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044e240(0,&DAT_0071abac,500,0x199,0,0x401b,0,3,0);
  if (DAT_005beb80 == 0) {
    FUN_00450010(DAT_0071760c + -1);
  }
  if (DAT_00645d02 == 0) {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
  (*(unsigned char *)((char *)&DAT_007153fc + 0)) = 0;
}
