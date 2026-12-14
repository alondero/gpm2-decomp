// MATCH: exact
// Oracle function at virtual address 0x00410ea0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006ba6e2;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00406770(byte param_1);
int FUN_00407810(undefined4 param_1,undefined4 param_2);
int FUN_00410f40(void);
int FUN_00410f50(void);
int FUN_00410f70(byte param_1);
int FUN_004eede0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_00410ea0(void)

{
  char *ff;

  FUN_005232f0();
  FUN_00527040();
  DAT_006ba6e2 = 0;
  FUN_004eede0();
  LoadStringA(DAT_006f7348,0x2520,&DAT_006dace0,0xff);
  ff = &DAT_006dace0;
  FUN_00405b30(ff,0x11a,0x130,0,FUN_00410f40,FUN_00410f50);
  FUN_00405c90(1);
  FUN_00406770(0);
  FUN_00410f70(0);
  FUN_00407810(FUN_00410f70,3000);
}
