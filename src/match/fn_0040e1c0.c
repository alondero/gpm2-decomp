// MATCH: exact
// Oracle function at virtual address 0x0040e1c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned short DAT_006b4754;
extern int DAT_006ba640;
extern int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006f7348;
extern unsigned char DAT_00715970;
extern unsigned char DAT_00715974;
extern unsigned char DAT_00715978;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_0040e2d0(void);
int FUN_0040e390(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040e1c0(int param_1)

{
  int iVar1;

  DAT_006ba640 = param_1;
  DAT_006dc704 = DAT_006be738;
  FUN_005232f0();
  FUN_00527040();
  LoadStringA(DAT_006f7348,0x12b6,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_00405b30(iVar1,0x180,0xc0,0,FUN_0040e2d0,FUN_0040e390);
  FUN_00405c90(1);
  FUN_00405f00(0,&DAT_00715970,0xb4,0x1e,0x3c,0x6d,0,(DAT_006b4754 & 1) * 2 + 1,0);
  FUN_00405f00(0,&DAT_00715974,0xb4,0x4e,0x3c,0x6d,0,(DAT_006b4754 & 2) + 1,0);
  FUN_00405f00(0,&DAT_00715978,0xb4,0x7e,0x3c,0x6d,0,((DAT_006b4754 & 0x100) >> 7) + 1,0);
  FUN_00406770(0);
}
