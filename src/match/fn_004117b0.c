// MATCH: exact
// Oracle function at virtual address 0x004117b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern char s_dumgame_pcx_00715c18[];
int FUN_00407550(void);
int FUN_004112e0(void);
int FUN_004118c0(int param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0042cc20(void);
int FUN_0043b8a0(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004875a0(void);
int FUN_004a2100(code *param_1);
int FUN_004f4b30(void);

void FUN_004117b0(void)

{
  int iVar1;
  int ff;
  int ss;
  
  LoadStringA(DAT_006f7348,0x12ed,&DAT_006e8a00,0xff);
  ff = (int)&DAT_006e8a00;
  LoadStringA(DAT_006f7348,0x12ec,&DAT_006dace0,0xff);
  ss = (int)&DAT_006dace0;
  if (FUN_0044d760(DAT_006e932c,ss,ff,0x31) == 1) {
    if (DAT_0057b2ee != 0) {
      FUN_004118c0(0);
    }
    else {
      FUN_004f4b30();
      GetSystemMenu(DAT_006e932c,1);
      iVar1 = FUN_004112e0();
      if (iVar1 != 0) {
        FUN_004a2100(FUN_00407550);
      }
      FUN_0042cc20();
      FUN_0043b8a0();
      if (iVar1 != 0) {
        FUN_00411d80(s_dumgame_pcx_00715c18,0x104);
      }
    }
  }
  else if ((DAT_0066dc37 != '\0') && (DAT_0067db2b == '\x01')) {
    FUN_004875a0();
  }
}
