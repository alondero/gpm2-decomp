// MATCH: partial (masked 87.4%, 19 differ)
// Oracle function at virtual address 0x00414700. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy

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

extern char DAT_00692f7c;
extern char DAT_006dd4f8;
extern char DAT_006e8a00;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
uint FUN_0042ae80(int param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int strchr();
int strcpy();

void FUN_00414700(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  short iVar3;
  char local_d4 [200];
  int local_c;
  int local_8;
  
  local_8 = FUN_004417d0(param_1,param_2);
  local_8 = local_8 + -1;
  iVar1 = *(int *)(&DAT_00692f7c + (param_2 + 4) * 0x40) + 3;
  local_c = (int)DAT_006dd4f8;
  if (param_3 != 0) {
    FUN_0049d850(iVar1,0x192,100,0x10);
  }
  DAT_006dd4f8 = 0xb;
  local_8 = 0xffffffff;
  local_8 = FUN_0042ae80(param_1,param_2);
  if (local_8 == -1) {
    LoadStringA(DAT_006f7348,0x21ff,&DAT_006e8a00,0xff);
    FUN_004039a0(&DAT_006e8a00,iVar1,0x192,0);
  }
  else {
    iVar3 = 0x20;
    pcVar2 = (char *)FUN_004087b0(local_8);
    pcVar2 = strchr(pcVar2,iVar3);
    if (pcVar2 == (char *)0x0) {
      pcVar2 = (char *)FUN_004087b0(local_8);
      strcpy(local_d4,pcVar2);
    }
    else {
      iVar3 = 0x20;
      pcVar2 = (char *)FUN_004087b0(local_8);
      pcVar2 = strchr(pcVar2,iVar3);
      strcpy(local_d4,pcVar2 + 1);
    }
    FUN_004039a0(local_d4,iVar1,0x192,0);
  }
  DAT_006dd4f8 = (undefined1)local_c;
  if (param_3 != 0) {
    FUN_0044d6a0(iVar1,0x192,100,0x10);
  }
}
