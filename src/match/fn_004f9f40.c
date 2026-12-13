// MATCH: exact
// Oracle function at virtual address 0x004f9f40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern char DAT_0069ec0d;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_0071b59c;
extern char DAT_0071b5a0;
extern char DAT_0071b5a4;
extern char DAT_0071b5a8;
extern char DAT_0071b5ac;
extern char DAT_0071b5b0;
extern char DAT_0071b5b4;
extern char DAT_0071b5b8;
extern char DAT_0071b5bc;
extern char DAT_0071b5c0;
extern char DAT_0071b5c4;
extern char DAT_0071b5c8;
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int FUN_004fa1c0(void);
int FUN_004fa210(void);
int FUN_004fa5e0(void);
int sprintf();

void FUN_004f9f40(void)

{
  int iVar1;

  char local_18 [20];
  
  FUN_0044e0e0(FUN_004fa210,FUN_004fa5e0,FUN_004fa1c0);
  FUN_0044e240(0,&DAT_0071b59c,0x23a,0xd1,0,0x69,0,7,0);
  FUN_0044e240(0,&DAT_0071b5a0,0x23a,0x103,0,0x65,0,9,0);
  FUN_0044e240(0,&DAT_0071b5a4,0x23a,0x135,0,0x61,0,0xb,0);
  FUN_0044e240(0,&DAT_0071b5a8,0x23a,0x167,0,99,0,0x11,0);
  FUN_00450010(DAT_0071760c + -2);
  FUN_00450010(DAT_0071760c + -3);
  FUN_00450010(DAT_0071760c + -4);
  FUN_0044e240(0,&DAT_0071b5ac,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044e240(0,&DAT_0071b5b0,500,0x199,0,0x72,0,5,0);
  FUN_0044e240(0,&DAT_0071b5b4,0x1ae,0x199,0,0x73,0,0x13,0);
  LoadStringA(DAT_006f7348,0x1c93,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_0044e240(0,iVar1,0x113,0x90,2,100,1,0,0);
  sprintf(local_18,&DAT_0071b5b8,(uint)(byte)(&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78]);
  FUN_0046f600(0x83,100,0xab,0x78,0,3,local_18,0);
  FUN_0044e240(0,&DAT_0071b5bc,0xc0,100,2,0,0,0,8);
  FUN_0044e240(0,&DAT_0071b5c0,0xac,100,2,0,0,0,0x10);
  FUN_0044e240(0,&DAT_0071b5c4,0x82,0x80,2,0,0,0,0x20);
  FUN_0044e240(0,&DAT_0071b5c8,0x82,0x96,2,0,0,0,0x20);
  FUN_0044ead0(0);
}
