// MATCH: exact
// Oracle function at virtual address 0x0044f7b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f70;
extern char DAT_00692f9c;
extern int (*DAT_00695f04)();
extern int DAT_006973c0;
extern unsigned int DAT_00715078;
extern int DAT_0071760c;
extern int DAT_00717610;
extern unsigned int DAT_00717618;
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fce0(void);
int FUN_0044fd80(int param_1);

void FUN_0044f7b0(void)

{
  int iVar2;
  int iVar1;
  
  iVar2 = FUN_0044fce0();
  if ((DAT_00717610 < (DAT_0071760c + 0)) && (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)) {
    if (((iVar2 + 0) < DAT_0071760c) && (*(int *)(&DAT_00692f70 + iVar2 * 0x40) != 10)) {
      iVar1 = FUN_0044fd80(iVar2 + 1);
      if (((iVar1 != 9999) && (DAT_0071760c > (iVar1 + 0))) &&
         (100 < *(int *)(&DAT_00692f9c + iVar1 * 0x40))) {
      }
    }
    if ((iVar2 + 0) != DAT_00717610) {
      DAT_006973c0 = 3;
      (*DAT_00695f04)();
      DAT_00717610 = 9999;
      return;
    }
  }
  if ((DAT_0071760c + 0) < DAT_00717610) {
    if (((iVar2 + 0) < DAT_0071760c) && (*(int *)(&DAT_00692f70 + iVar2 * 0x40) != 10)) {
      iVar1 = FUN_0044fd80(iVar2 + 1);
      if (((iVar1 != 9999) && (DAT_0071760c > (iVar1 + 0))) &&
         (100 < *(int *)(&DAT_00692f9c + iVar1 * 0x40))) {
      }
    }
    if (((iVar2 + 0 < DAT_0071760c) && ((DAT_00690a00 & 0x10) != 0)) &&
       (*(int *)(&DAT_00692f70 + iVar2 * 0x40) == 10)) {
      if ((DAT_006973c0 == 3) || (DAT_006973c0 == 0)) {
        DAT_006973c0 = 1;
      }
      else {
        DAT_006973c0 = 2;
      }
      DAT_00717610 = iVar2;
      (*DAT_00695f04)();
      return;
    }
  }
  if ((DAT_00715078 != 0) || (DAT_00717610 == 9999)) {
  }
  else {
    if (iVar2 + 0 == DAT_00717610) {
      if (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 9) {
        DAT_00690a00 |= 2;
        DAT_00690a00 &= 0xfe;
        (*DAT_00695f04)();
      }
      else if (DAT_00717618 != 0x40) {
        DAT_00717618 = 0x40;
        FUN_0044eb90(DAT_00717610,DAT_00717618);
      }
    }
    else if (DAT_00717618 != 0) {
      DAT_00717618 = 0;
      FUN_0044eb90(DAT_00717610,DAT_00717618);
    }
  }
}
