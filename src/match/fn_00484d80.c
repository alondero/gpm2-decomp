// MATCH: exact
// Oracle function at virtual address 0x00484d80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00589fa4;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066d3b2;
extern unsigned char DAT_0067db2a;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071760c;
int FUN_00407550(void);
int FUN_004126e0(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044e9c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_00484ef0(void);
int FUN_00485330(void);
int FUN_00487760(void);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_0050ac70(void);
undefined4 FUN_0051ef20(int param_1);

void FUN_00484d80(void)

{
  int local_c;
  int local_8;
  
  DAT_0067db2a = 0;
  DAT_0066d3b2 = 1;
  FUN_00482840(0x40,0);
  FUN_00487760();
  FUN_0044e0e0(FUN_00484ef0,FUN_00485330,FUN_00407550);
  FUN_0044e800(0,0,0x191,0x280,0x1cc);
  if (((DAT_0057b2ee != 0) && (DAT_00589fa4 != 200)) && ((&DAT_0057b2e6)[0] != DAT_00589fa4)) {
    FUN_00450010(DAT_0071760c + -1);
  }
  for (local_c = 0; local_c < 0x27; local_c = local_c + 1) {
    if (FUN_0051ef20(local_c) != 0) {
      local_8 = (int)*(short *)(local_c * 0x606 + DAT_00638ba8);
      if (local_8 + 0x13 >= 0x280) {
        local_8 = 0x26d;
      }
      FUN_0044e9c0(local_c,local_8,(int)*(short *)(local_c * 0x606 - -2 + DAT_00638ba8),0x12,0xd);
    }
  }
  FUN_0044ead0(0);
  FUN_004126e0();
  FUN_004f7d80(0,DAT_006e932c);
  FUN_004f5770(FUN_004f58c0(1));
  FUN_0050ac70();
}
