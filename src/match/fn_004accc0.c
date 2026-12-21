// MATCH: exact
// Oracle function at virtual address 0x004accc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern short DAT_0061b262;
extern short DAT_00638cf0;
extern unsigned int DAT_00651108;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern short DAT_0067d9d6;
extern short DAT_0067db2c;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern char DAT_007153fc;
extern unsigned int DAT_00718758;
extern int DAT_0071875c;
extern char s_dumgame_pcx_00719040[];
extern char s_dumgame_pcx_0071904c[];
extern char s_dumgame_pcx_00719058[];
extern char s_dumgame_pcx_00719064[];
extern char s_dumgame_pcx_00719088[];
extern char s_dumgame_pcx_00719094[];
extern char s_dumrace_pcx_00719070[];
extern char s_dumrace_pcx_0071907c[];
int FUN_00407550();
int FUN_0040b0a0(void);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1,int param_2);
int FUN_0042bf40();
int FUN_0042cbf0();
int FUN_00480420(void);
int FUN_004815c0(int param_1);
int FUN_00489800(void);
int FUN_004a2100(code *param_1);
int FUN_004a3cf0(void);
int FUN_004a3d20(void);
int FUN_004a8f30(int param_1);
int FUN_004aa1c0();
int FUN_004ab0e0(void);
int FUN_004f4b30(void);
int FUN_0050b0c0();
int FUN_0050b100(void);
int FUN_0050bd90();
int FUN_005131c0(int player,int a,int b);
int FUN_00518b90();
int FUN_00523130();
int FUN_00523150(void);
int FUN_0052bcb0();

void FUN_004accc0(void)

{
  
  if (DAT_0066dc37 != '\0') {
    FUN_004a2100((void *)FUN_00407550);
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00518b90();
    FUN_00489800();
    FUN_004815c0(1);
    DAT_00651108 = 0;
    FUN_0050bd90();
    switch(DAT_0061b262) {
    case 1:
      FUN_0050b100();
      break;
    case 3:
      DAT_0066d40a = 1;
      DAT_00718758 = 1;
      DAT_0071875c = 1;
      FUN_005131c0((int)DAT_00638cf0,(int)DAT_0067db2c,1);
      FUN_00411d80(s_dumgame_pcx_00719040,0x104);
      break;
    case 5:
      FUN_004a8f30(0);
      FUN_004ab0e0();
      FUN_00411d80(s_dumgame_pcx_0071904c,0x104);
      break;
    case 6:
      FUN_004aa1c0();
      FUN_00411d80(s_dumgame_pcx_00719058,0x104);
      break;
    case 4:
      FUN_0050b0c0();
      FUN_00411d80(s_dumgame_pcx_00719064,0x104);
      break;
    case 2:
      if (DAT_0067d9d6 != 0) {
        FUN_0052bcb0();
        FUN_00411d80(s_dumrace_pcx_00719070,0x104);
      }
      else {
        FUN_00480420();
        FUN_00411d80(s_dumrace_pcx_0071907c,0x104);
      }
      break;
    case 7:
      FUN_0052bcb0();
      FUN_00411d80(s_dumgame_pcx_00719088,0x104);
      break;
    }
    (*(unsigned char *)((char *)&DAT_007153fc + 0)) = 0;
    FUN_00523150();
  }
  else {
    FUN_004f4b30();
    FUN_004a3d20();
    FUN_004a3cf0();
    FUN_00523130();
    if (FUN_004112e0() != 0) {
      FUN_004a2100((void *)FUN_00407550);
    }
    FUN_0042cbf0();
    FUN_0042bf40();
    FUN_0040b0a0();
    FUN_00411d80(s_dumgame_pcx_00719094,0x104);
  }
}
