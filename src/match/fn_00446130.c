// MATCH: exact
// Oracle function at virtual address 0x00446130. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern unsigned short DAT_006dc7e0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern unsigned char DAT_007172e0;
extern unsigned char DAT_007172e4;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_compicon_edy_007172d0[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0040d760(void);
int FUN_004462c0(void);
int FUN_004463c0(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);

void FUN_00446130(void)

{
  int iVar1;
  int iVar2;

  DAT_006dc7e0 = 0;
  FUN_00403340(s_compicon_edy_007172d0,DAT_006f7344,0xa000);
  FUN_0040d760();
  DAT_006dc704 = DAT_006be738;
  FUN_0044e0e0(FUN_004462c0,FUN_004463c0,FUN_00407550);
  FUN_0044e240(3,&DAT_007172e0,0x23a,0x199,2,0x400d,1,5,0);
  FUN_0044e240(3,&DAT_007172e4,500,0x199,2,0x401b,1,9,0);
  FUN_0046f600(0x1c,0x68,0x9c,0x7b,0,9,&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,8);
  FUN_0046f600(0xa6,0x68,299,0x7b,0,0x11,(&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],8);
  LoadStringA(DAT_006f7348,0x125f,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_0044e240(3,iVar1,0xa6,0x8c,3,0x6c,8,0,0);
  LoadStringA(DAT_006f7348,0x1260,&DAT_006dace0,0xff);
  iVar2 = (int)&DAT_006dace0;
  FUN_0044e240(3,iVar2,0x1c,0x8c,4,0x73,1,0,0);
  FUN_0044ead0(0);
}
