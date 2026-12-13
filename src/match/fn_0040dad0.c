// MATCH: exact
// Oracle function at virtual address 0x0040dad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_006b4756;
extern unsigned char DAT_006b9560;
extern int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006f7348;
extern unsigned char DAT_00715958;
extern char s_tickcros_edy_00715948[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_0040dbd0(void);
int FUN_0040dda0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040dad0(void)

{
  unsigned int iVar1;

  int local_8;
  
  local_8 = 0;
  FUN_005232f0();
  FUN_00527040();
  DAT_006dc704 = DAT_006be738;
  FUN_00403340(s_tickcros_edy_00715948,&DAT_006b9560,0xdc0);
  LoadStringA(DAT_006f7348,0x12a2,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_00405b30(iVar1,0x1c0,0x140,0,FUN_0040dbd0,FUN_0040dda0);
  FUN_00405c90(1);
  for (; local_8 < 5; local_8 = local_8 + 1) {
    FUN_00405f00(0,&DAT_00715958,0xb4,local_8 * 0x30 + 0x1e,0x3c,0x6d,0,
                 (((int)(uint)DAT_006b4756 >> (byte)local_8 & 1U) != 0 ? 3 : 1),0);
  }
  FUN_00406770(0);
}
