// MATCH: partial (masked 89.6%, 25 differ)
// Oracle function at virtual address 0x004bf350. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb50;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006bec2e;
extern unsigned char DAT_006bec30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned char DAT_006e8b30;
int FUN_004e59b0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
uint FUN_004f1d00(uint param_1,int param_2,uint param_3);
int rand();

void FUN_004bf350(void)

{
  struct {
    int sVar1;
    int sVar2;
    int uVar3;
    undefined4 uVar4;
    int uVar5;
    int iVar6;
    int iVar7;
    int local_24;
  } s;
  
  for (s.local_24 = 0; s.local_24 < 5; s.local_24 = s.local_24 + 1) {
    s.uVar4 = FUN_004f1d00(*(undefined4 *)(&DAT_006e8b30 + s.local_24 * 0x24),2,0xfa);
    *(undefined4 *)(&DAT_006e8b30 + s.local_24 * 0x24) = s.uVar4;
    s.uVar4 = FUN_004f1d00(*(undefined4 *)(&DAT_006bec30 + s.local_24 * 0x24),2,0xfa);
    *(undefined4 *)(&DAT_006bec30 + s.local_24 * 0x24) = s.uVar4;
  }
  s.uVar5 = (uint)DAT_0069eb50;
  s.sVar1 = *(short *)(&DAT_006dfa4e + s.uVar5 * 0x24);
  s.sVar2 = *(short *)(&DAT_006bec2e + (uint)DAT_0069eb3c * 0x24);
  for (s.local_24 = 0; s.local_24 < 5; s.local_24 = s.local_24 + 1) {
    s.iVar6 = rand();
    s.iVar6 = (s.iVar6 * 5) / 0x7fff;
    s.iVar7 = rand();
    s.iVar7 = (s.iVar7 * 5) / 0x7fff;
    s.uVar4 = *(undefined4 *)(&DAT_006bec30 + s.iVar6 * 0x24);
    *(undefined4 *)(&DAT_006bec30 + s.iVar6 * 0x24) = *(undefined4 *)(&DAT_006bec30 + s.iVar7 * 0x24);
    *(undefined4 *)(&DAT_006bec30 + s.iVar7 * 0x24) = s.uVar4;
    s.uVar3 = *(undefined2 *)(&DAT_006bec2e + s.iVar6 * 0x24);
    *(undefined2 *)(&DAT_006bec2e + s.iVar6 * 0x24) = *(undefined2 *)(&DAT_006bec2e + s.iVar7 * 0x24);
    *(undefined2 *)(&DAT_006bec2e + s.iVar7 * 0x24) = s.uVar3;
  }
  for (s.local_24 = 0; s.local_24 < 5; s.local_24 = s.local_24 + 1) {
    s.iVar6 = rand();
    s.iVar6 = (s.iVar6 * 5) / 0x7fff;
    s.iVar7 = rand();
    s.iVar7 = (s.iVar7 * 5) / 0x7fff;
    s.uVar4 = *(undefined4 *)(&DAT_006dfa50 + s.iVar6 * 0x24);
    *(undefined4 *)(&DAT_006dfa50 + s.iVar6 * 0x24) = *(undefined4 *)(&DAT_006dfa50 + s.iVar7 * 0x24);
    *(undefined4 *)(&DAT_006dfa50 + s.iVar7 * 0x24) = s.uVar4;
    s.uVar3 = *(undefined2 *)(&DAT_006dfa4e + s.iVar6 * 0x24);
    *(undefined2 *)(&DAT_006dfa4e + s.iVar6 * 0x24) = *(undefined2 *)(&DAT_006dfa4e + s.iVar7 * 0x24);
    *(undefined2 *)(&DAT_006dfa4e + s.iVar7 * 0x24) = s.uVar3;
  }
  if ((DAT_006adb1e != '\t') || (DAT_0069eb24 != 0)) {
    if (s.uVar5 < 5) {
      if (s.sVar1 < *(short *)(&DAT_006dfa4e + s.uVar5 * 0x24)) {
        FUN_004e59b0(0x2a,0,0);
      }
      else if (*(short *)(&DAT_006dfa4e + s.uVar5 * 0x24) < s.sVar1) {
        FUN_004e59b0(0x2b,0,0);
      }
    }
    if (*(short *)(&DAT_006bec2e + (uint)DAT_0069eb3c * 0x24) != s.sVar2) {
      FUN_004e59b0(0x1e,0,0);
    }
  }
}
