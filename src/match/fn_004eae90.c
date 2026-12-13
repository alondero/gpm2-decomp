// MATCH: exact
// Oracle function at virtual address 0x004eae90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern short DAT_00645d02;
extern int DAT_006f7344;
extern int DAT_00713cf0;
extern char DAT_0071b140;
extern int DAT_0071be7c;
extern char s_dumgame_pcx_0071b144[];
extern char s_redbloks_edy_0071b130[];
extern char s_resulcar_edy_0071b120[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_00407790(undefined4 param_1,undefined4 param_2);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
int FUN_004a2100(code *param_1);
int FUN_004eafb0(void);
int FUN_004eafd0(void);
int FUN_004eb040(void);
int FUN_004eb3f0(void);

void FUN_004eae90(void)

{
  DAT_005b0ae0 = 0;
  DAT_0071be7c = 2;
  DAT_005b0b04 = 0x15e;
  if (DAT_0057b2ee != 0) {
    FUN_004a2100(FUN_00407550);
  }
  FUN_00403340(s_resulcar_edy_0071b120,DAT_006f7344,62000);
  FUN_00403340(s_redbloks_edy_0071b130,DAT_00713cf0,0x6e9a);
  FUN_0044e0e0(FUN_004eafb0,FUN_004eafd0,FUN_00407550);
  FUN_0044e240(2,&DAT_0071b140,0x23a,0x199,2,0x400d,1,1,0);
  if (DAT_00645d02 != 10) {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
  if (DAT_0057b2ee != 0) {
    FUN_00407790(FUN_004eb040,1);
    FUN_004eb040();
  }
  else {
    FUN_00407790(FUN_004eb3f0,0xf);
  }
  if (DAT_0057b2ee != 0) {
    FUN_00411d80(s_dumgame_pcx_0071b144,0x104);
  }
}
