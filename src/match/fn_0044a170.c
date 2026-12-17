// MATCH: partial (masked 86.4%, 34 differ)
// Oracle function at virtual address 0x0044a170. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0069743c;
extern unsigned int DAT_00697440;
extern unsigned int DAT_00697444;
extern unsigned int DAT_0069c8bc;
extern unsigned char DAT_0069c8cd;
extern unsigned int DAT_0069c8f8;
extern unsigned char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c948;
extern unsigned char DAT_0069c990;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned char DAT_00716fc0;
extern unsigned char DAT_00716fd0;
extern unsigned char DAT_00717440;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_004066b0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6);
int FUN_00406770(byte param_1);
int FUN_00407420(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_0044a4c0(void);
int FUN_0044a6e0(void);
int FUN_0044ac50(int param_1,byte param_2);

void FUN_0044a170(int param_1,byte param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int local_24;
  int local_1c;
  int local_18;
  
  local_24 = 0;
  local_18 = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  iVar1 = *(int *)(&DAT_00692f7c + param_1 * 0x40);
  DAT_00697444 = param_1;
  FUN_0044ac50(param_1,0x42);
  DAT_00697440 = 0x50;
  for (; local_24 < (int)(uint)(byte)(&DAT_00716fc0)[param_2]; local_24 = local_24 + 1) {
    LoadStringA(DAT_006f7348,*(int *)(&DAT_00716fd0 + (uint)param_2 * 4) + local_24,&DAT_006dace0,
                0xff);
    iVar2 = FUN_00407d40(&DAT_006dace0,0);
    if (DAT_00697440 < iVar2 + 0x20) {
      DAT_00697440 = iVar2 + 0x20;
    }
  }
  DAT_0069743c = 0;
  for (local_24 = 0; local_24 < (int)(uint)param_2; local_24 = local_24 + 1) {
    DAT_0069743c = DAT_0069743c + (uint)(byte)(&DAT_00716fc0)[local_24] * 2;
  }
  if (0x27e < DAT_00697440 + local_18) {
    local_18 = iVar1 - DAT_00697440;
  }
  if (local_18 < 0) {
    local_18 = 0;
  }
  if ((int)(*(int *)(&DAT_00692f80 + param_1 * 0x40) + (uint)(byte)(&DAT_00716fc0)[param_2] * 0x10)
      < 0x1cc) {
    local_1c = *(int *)(&DAT_00692f80 + param_1 * 0x40);
  }
  else {
    local_1c = *(int *)(&DAT_00692f78 + param_1 * 0x40) +
               (uint)(byte)(&DAT_00716fc0)[param_2] * -0x10;
  }
  if (local_1c < 0x15) {
    local_1c = 0x15;
  }
  DAT_0069c8cd = 0;
  DAT_0069c8f8 = 0;
  DAT_0069c990 = param_2;
  DAT_0069c93e = 0xff;
  DAT_0069c948 = 0;
  DAT_0069c8bc = param_3;
  FUN_00405b30(&DAT_00717440,0,0,1,(void *)FUN_0044a4c0,(void *)FUN_0044a6e0);
  DAT_0071508c = DAT_0071508c | 0x24;
  DAT_006e8eec = 0;
  DAT_006be744 = 0;
  DAT_0069c944 = (undefined2)local_18;
  DAT_0069c946 = (undefined2)local_1c;
  for (local_24 = 0; local_24 < (int)(uint)(byte)(&DAT_00716fc0)[param_2]; local_24 = local_24 + 1)
  {
    FUN_00407420(local_24,DAT_0069c944,local_1c,DAT_00697440,0x10);
    local_1c = local_1c + 0x10;
  }
  FUN_00407420(0xffffffff,0,0,0x280,0x1cc);
  FUN_004066b0(0x15,0,0,1,1,0x4026);
  FUN_004066b0(0x16,0,0,1,1,0x4028);
  FUN_004066b0(0x17,0,0,1,1,0x400d);
  FUN_004066b0(0x17,0,0,1,1,0x4020);
  FUN_004066b0(0x18,0,0,1,1,0x401b);
  FUN_00406770(0);
  DAT_00715090 = (uint)(byte)(&DAT_00716fc0)[param_2];
}
