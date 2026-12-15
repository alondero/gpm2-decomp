// MATCH: partial
// Oracle function at virtual address 0x00419450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define rand rand_hidden
#include <windows.h>
#undef memcpy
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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f339;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006adb7f;
extern unsigned char DAT_006adb8b;
int FUN_00427580(int param_1,int param_2);
int FUN_004417d0(uint param_1,uint param_2);
int memcpy();
int rand();

void FUN_00419450(undefined1 param_1,int param_2,undefined1 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int local_14;
  int local_c;
  
  do {
    iVar2 = rand();
    iVar2 = (iVar2 * 0x1e) / 0x7fff;
  } while ((byte)(&DAT_006adb21)[(iVar2 + 0x1e) * 0xae] < 0xe);
  if (param_2 < 0x4e) {
    if (((&DAT_006adb21)[param_2 * 0xae] != '\x0e') && (param_2 != 0x4e)) {
      uVar1 = 0x7fff;
      for (local_14 = 0; local_14 < 0xd; local_14 = local_14 + 1) {
        if (((&DAT_0069eb3b)[local_14 * 0xe78] == '\0') &&
           (iVar3 = FUN_004417d0(local_14,0),
           *(ushort *)(&DAT_006adb5a + (iVar3 + -1) * 0xae) < uVar1)) {
          iVar3 = FUN_004417d0(local_14,0);
          uVar1 = *(ushort *)(&DAT_006adb5a + (iVar3 + -1) * 0xae);
          local_c = local_14;
        }
      }
      iVar3 = FUN_004417d0(local_c,1);
      (&DAT_006adb22)[(iVar3 + -1) * 0xae] = 2;
      iVar3 = FUN_004417d0(local_c,0);
      (&DAT_006adb22)[(iVar3 + -1) * 0xae] = 1;
      iVar3 = FUN_004417d0(local_c,2);
      iVar3 = iVar3 + -1;
      if (-1 < iVar3) {
        memcpy(&DAT_006adb20 + iVar3 * 0xae,&DAT_006adb20 + param_2 * 0xae,0xae);
        (&DAT_006adb21)[iVar3 * 0xae] = (undefined1)local_c;
        (&DAT_006adb22)[iVar3 * 0xae] = 0;
      }
    }
  }
  else {
    do {
      param_2 = param_2 + -1;
      if (param_2 < 0) break;
    } while ((&DAT_006adb21)[param_2 * 0xae] != '\x0e');
  }
  FUN_00427580(iVar2 + 0x3c,param_2);
  if ((&DAT_006adb21)[param_2 * 0xae] != '\x0e') {
    (&DAT_006adb21)[param_2 * 0xae] = param_1;
    (&DAT_006adb22)[param_2 * 0xae] = param_3;
  }
  (&DAT_006adb8b)[param_2 * 0xae] = 0;
  (&DAT_006adb7f)[param_2 * 0xae] = 0xff;
  (&DAT_0069f339)[(uint)(byte)(&DAT_006adb21)[param_2 * 0xae] * 0xe78 + param_2] = 0;
}
