// MATCH: exact
// Oracle function at virtual address 0x00424d80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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
extern unsigned char DAT_0069d240;
extern char DAT_0069dc50;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006ac4e0;
extern char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_00715f00;
extern int DAT_0071760c;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d670(int a1, int a2, int a3, int a4);
int FUN_00450160(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);
char *FUN_004a63f0(int param_1, int param_2);
int FUN_00520450(int param_1);
int rand();
int sprintf();

void FUN_00424d80(int param_1,undefined4 param_2,undefined4 param_3)

{
  struct {
    char *slot9;
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    undefined *local_d8;
    char cVar1;
    int iVar2;
    char local_cc [200];
  } fr;
  
  fr.cVar1 = (char)((rand() << 2) / 0x7fff);
  if (param_1 == -1 || param_1 == 0x47) {
    return;
  }
  if (param_1 == 0x48) {
    return;
  }
  DAT_006dd4f8 = 100;
  fr.iVar2 = FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,0x1e
                       ,DAT_006b742c + 0xf,0);
  LoadStringA(DAT_006f7348,0x197b,&DAT_006dace0,0xff);
  fr.slot0 = &DAT_006dace0;
  sprintf(fr.local_cc,fr.slot0,FUN_004a63f0(&DAT_00715f00,param_2),param_3);
  DAT_006b742c = DAT_006b742c + 0xf;
  FUN_004039a0(fr.local_cc,fr.iVar2 + 10,DAT_006b742c,0);
  DAT_006dd4f8 = 0xb;
  switch(DAT_006e9328) {
  case 4:
    fr.local_d8 = &DAT_006b10e0 + (char)(&DAT_006b3d30)[DAT_0069c994 * 0x4c] * 0x14;
    break;
  case 5:
    fr.local_d8 = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[DAT_0069c994 * 0x4c] * 0x14;
    break;
  case 6:
    fr.local_d8 = &DAT_0069dc50 + (char)(&DAT_006ad150)[DAT_0069c994 * 0x4c] * 0x14;
    break;
  case 7:
    fr.local_d8 = &DAT_006b30e0 + (char)(&DAT_0069d240)[DAT_0069c994 * 0x4e] * 0x14;
    break;
  }
  fr.local_d8 = (undefined *)FUN_00520450((int)fr.local_d8);
  fr.iVar2 = FUN_004039a0(fr.local_d8,0x1e,DAT_006b742c + 0xf,0);
  switch(param_1) {
  case 0xe:
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,0x2cc,&DAT_006dace0,0xff);
    fr.slot1 = &DAT_006dace0;
    FUN_004039a0(fr.slot1,fr.iVar2 + 10,DAT_006b742c,0);
    break;
  default:
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,(int)fr.cVar1 + (param_1 * 1 - 1) * 4 + 0x2ef,&DAT_006dace0,0xff);
    fr.slot2 = &DAT_006dace0;
    FUN_004039a0(fr.slot2,fr.iVar2 + 10,DAT_006b742c,0);
    break;
  }
  switch(param_1) {
  case 4:
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,0x197c,&DAT_006dace0,0xff);
    fr.slot3 = &DAT_006dace0;
    FUN_004039a0(fr.slot3,fr.iVar2 + 10,DAT_006b742c,0);
    break;
  case 6:
    switch(fr.cVar1) {
    case 0:
    case 1:
      DAT_006b742c = DAT_006b742c + 0xf;
      LoadStringA(DAT_006f7348,0x197d,&DAT_006dace0,0xff);
      fr.slot4 = &DAT_006dace0;
      FUN_004039a0(fr.slot4,fr.iVar2 + 10,DAT_006b742c,0);
      break;
    case 2:
      DAT_006b742c = DAT_006b742c + 0xf;
      LoadStringA(DAT_006f7348,0x197e,&DAT_006dace0,0xff);
      fr.slot5 = &DAT_006dace0;
      FUN_004039a0(fr.slot5,fr.iVar2 + 10,DAT_006b742c,0);
      break;
    default:
      DAT_006b742c = DAT_006b742c + 0xf;
      LoadStringA(DAT_006f7348,0x197f,&DAT_006dace0,0xff);
      fr.slot6 = &DAT_006dace0;
      FUN_004039a0(fr.slot6,fr.iVar2 + 10,DAT_006b742c,0);
      break;
    }
    break;
  default:
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,0x1980,&DAT_006dace0,0xff);
    fr.slot7 = &DAT_006dace0;
    FUN_004039a0(fr.slot7,fr.iVar2 + 10,DAT_006b742c,0);
    break;
  }
  if (DAT_0069c998 == 1) {
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,0x1981,&DAT_006dace0,0xff);
    fr.slot8 = &DAT_006dace0;
    FUN_004039a0(fr.slot8,fr.iVar2 + 10,DAT_006b742c,0);
    DAT_006b742c = DAT_006b742c + 0xf;
    LoadStringA(DAT_006f7348,0x1982,&DAT_006dace0,0xff);
    fr.slot9 = &DAT_006dace0;
    FUN_004039a0(fr.slot9,fr.iVar2 + 10,DAT_006b742c,0);
    FUN_00450160(DAT_0071760c + -1,0);
    FUN_00451620(DAT_0071760c + -1,1);
    DAT_0071760c = DAT_006ba6e4 + -5;
    FUN_0044d670(0,0x122,0x280,0x1cc);
  }
  FUN_0044d670(0x1e,0xfa,0x1c2,0x1ea);
}
