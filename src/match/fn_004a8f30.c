// MATCH: exact
// Oracle function at virtual address 0x004a8f30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00007f02;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned short DAT_00651b48;
extern unsigned char DAT_0067db30;
extern unsigned int DAT_006be738;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00718c44;
extern char s_dumgame_pcx_00718c38[];
int FUN_00407550(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004a9420(void);
int FUN_004a9d50(void);
int FUN_004aa050(void);
int FUN_004f4b30(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_00523130(void);

void FUN_004a8f30(int param_1)

{
  int local_8;
  
  FUN_004f4b30();
  if (DAT_0057b2ee != 0) {
    FUN_00523130();
  }
  FUN_00411d80(s_dumgame_pcx_00718c38,0x104);
  for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
    *(undefined4 *)(&DAT_0067db30 + local_8 * 4) = 0;
  }
  DAT_006dc704 = DAT_006be738;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    FUN_0044e0e0(FUN_004a9d50,FUN_004aa050,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_004a9420,FUN_004aa050,FUN_00407550);
  }
  FUN_0044e240(2,&DAT_00718c44,0x23a,0x199,2,0x400d,1,5,0);
  if (param_1 != 0) {
    FUN_00450010(DAT_0071760c + -1);
    FUN_00509e50(&DAT_00007f02);
  }
  FUN_0044ead0(0);
  DAT_00651b48 = (undefined2)param_1;
  FUN_004f7d80(0,DAT_006e932c);
  FUN_00523130();
}
