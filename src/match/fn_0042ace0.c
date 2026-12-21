// MATCH: partial (masked 93.7%, 8 differ)
// Oracle function at virtual address 0x0042ace0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_00715f70;
extern unsigned char DAT_00715f74;
extern unsigned char DAT_00715f78;
extern unsigned char DAT_00715f7c;
int FUN_00403830(int param_1, int param_2, int param_3, int param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004a61e0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5);

undefined4 FUN_0042ace0(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  
  if ((&DAT_006adb50)[param_1 * 0xae] != '\0') {
    uVar1 = FUN_004039a0(&DAT_00715f70,param_2,param_3,0);
    if (param_4 != 0) {
      param_2 = FUN_004a61e0(&DAT_00715f74,*(undefined4 *)(&DAT_006adb24 + param_1 * 0xae),uVar1,
                             param_3,0);
    }
    else {
      param_2 = FUN_00403830(*(undefined4 *)(&DAT_006adb24 + param_1 * 0xae),uVar1,param_3,0);
    }
    uVar1 = FUN_004039a0(&DAT_00715f78,param_2,param_3,0);
  }
  else {
    if (param_4 != 0) {
      uVar1 = FUN_004a61e0(&DAT_00715f7c,*(undefined4 *)(&DAT_006adb24 + param_1 * 0xae),param_2,
                           param_3,0);
    }
    else {
      uVar1 = FUN_00403830(*(undefined4 *)(&DAT_006adb24 + param_1 * 0xae),param_2,param_3,0);
    }
  }
  return uVar1;
}
