// MATCH: exact
// Oracle function at virtual address 0x00453530. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069c874;
extern unsigned char DAT_0069def6;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_006b60d0;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char DAT_00717674;
extern unsigned char DAT_00717678;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
char * FUN_00477ad0(char *param_1,char *param_2);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int sprintf();

void FUN_00453530(void)

{
  int iVar1;
  int local_e8;
  undefined4 uVar1;
  int ff;
  int cc;
  int ss;
  int cccc;
  char local_e4 [132];
  undefined1 local_60 [92];
  
  uVar1 = 0;
  LoadStringA(DAT_006f7348,0x2222,&DAT_006dace0,0xff);
  cccc = (int)&DAT_006dace0;
  sprintf(local_e4,cccc,FUN_00477ad0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14,local_60));
  FUN_00406de0(local_e4,0x14,0x1e,0,100);
  if (*(int *)(&DAT_0069def6 + DAT_006e8b04 * 0x20) == 0) {
    LoadStringA(DAT_006f7348,0x2223,&DAT_006dace0,0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00406de0(iVar1,0x14,0x3c,0,0xdc);
  }
  else {
    LoadStringA(DAT_006f7348,0x2224,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    FUN_00406de0(ff,0x14,0x3c,0,0xdc);
    LoadStringA(DAT_006f7348,0x2225,&DAT_006dace0,0xff);
    ss = (int)&DAT_006dace0;
    sprintf(local_e4,ss,(uint)DAT_0069c874);
    local_e8 = FUN_00406de0(local_e4,0x14,0x4b,0,0xdc);
    DAT_006dd4f8 = 0xb;
    local_e8 = FUN_004a61e0(&DAT_00717674,*(undefined4 *)(&DAT_0069def6 + DAT_006e8b04 * 0x20),local_e8,
                         DAT_006be744 + 0x4b,0);
    FUN_00406de0(&DAT_00717678,local_e8,0x4b,0,0xdc);
    LoadStringA(DAT_006f7348,0x2226,&DAT_006dace0,0xff);
    cc = (int)&DAT_006dace0;
    FUN_00406de0(cc,0x14,0x6e,0,0xdc);
  }
}
