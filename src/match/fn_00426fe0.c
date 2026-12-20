// MATCH: partial (masked 85.7%, 36 differ)
// Oracle function at virtual address 0x00426fe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006adb50;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00715f34;
extern char DAT_00715f38;
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_00417310(int param_1,int param_2);
uint FUN_0042b1d0(undefined4 param_1,undefined4 param_2);
int FUN_0044d670(int a1, int a2, int a3, int a4);
int FUN_00450160(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);
char *FUN_004a63f0(int param_1, int param_2);
int FUN_00520450(int param_1);
int sprintf();

void FUN_00426fe0(int param_1,undefined4 param_2,undefined4 param_3)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
    char *slot4;
  } s;
  int iVar1;
  undefined4 uVar2;
  short iVar3;
  char local_cc [200];
  
  if (((param_1 != -1) && (param_1 != 0x47)) && (param_1 != 0x48)) {
    DAT_006dd4f8 = 100;
    iVar1 = FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,
                         0x1e,DAT_006b742c + 0xf,0);
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == '\0') {
      LoadStringA(DAT_006f7348,0x19aa,&DAT_006dace0,0xff);
      s.slot0 = &DAT_006dace0;
      uVar2 = FUN_004a63f0(&DAT_00715f38,param_2,param_3);
      sprintf(local_cc,s.slot0,uVar2);
    }
    else {
      LoadStringA(DAT_006f7348,0x2769,&DAT_006dace0,0xff);
      s.slot1 = &DAT_006dace0;
      uVar2 = FUN_004a63f0(&DAT_00715f34,param_2,param_3);
      sprintf(local_cc,s.slot1,uVar2);
    }
    DAT_006b742c = DAT_006b742c + 0xf;
    FUN_004039a0(local_cc,iVar1 + 10,DAT_006b742c,0);
    DAT_006dd4f8 = 0xb;
    uVar2 = FUN_004087b0(DAT_0069c994);
    uVar2 = FUN_00520450(uVar2,0x1e,DAT_006b742c + 0xf,0);
    iVar1 = FUN_004039a0(uVar2);
    if (param_1 == 0x4b) {
      uVar2 = FUN_0042b1d0((int)DAT_006dc7e0,DAT_0069c998);
      LoadStringA(DAT_006f7348,0x3af5,&DAT_006dace0,0xff);
      s.slot2 = &DAT_006dace0;
      sprintf(local_cc,s.slot2,uVar2);
      DAT_006b742c = DAT_006b742c + 0xf;
      FUN_004039a0(local_cc,iVar1 + 10,DAT_006b742c,0);
    }
    else {
      DAT_006b742c = DAT_006b742c + 0xf;
      LoadStringA(DAT_006f7348,param_1 + 700,&DAT_006dace0,0xff);
      s.slot3 = &DAT_006dace0;
      FUN_004039a0(s.slot3,iVar1 + 10,DAT_006b742c,0);
    }
    iVar3 = FUN_00417310((int)DAT_006dc7e0,DAT_0069c994);
    if (iVar3 == 0) {
      DAT_006b742c = DAT_006b742c + 0xf;
      LoadStringA(DAT_006f7348,0x19ab,&DAT_006dace0,0xff);
      s.slot4 = &DAT_006dace0;
      FUN_004039a0(s.slot4,iVar1 + 10,DAT_006b742c,0);
      FUN_00450160(DAT_006ba6e4 + -1,0);
      FUN_00451620(DAT_006ba6e4 + -1,1);
    }
    FUN_0044d670(0x1e,0xfa,0x1c2,0x1ea);
  }
}
