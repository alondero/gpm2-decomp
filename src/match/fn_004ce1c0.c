// MATCH: exact
// Oracle function at virtual address 0x004ce1c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern char DAT_006adb8b;
int FUN_004417d0(uint param_1,uint param_2);

undefined4 FUN_004ce1c0(int param_1)

{
  int mm;
  int pp;
  int jj;
  int ww;
  
  if ((&DAT_006adb8b)[param_1 * 0xae] != 0) {
    return 0;
  }
  if ((byte)(&DAT_006adb29)[param_1 * 0xae] < 4) {
    return 0;
  }
  mm = (&DAT_006adb21)[param_1 * 0xae];
  if (mm >= 0xe) {
    return 0;
  }
  pp = FUN_004417d0(mm,0);
  jj = FUN_004417d0(mm,1);
  ww = FUN_004417d0(mm,2);
  if (((((&DAT_006adb22)[param_1 * 0xae] == 0) &&
       ((&DAT_006adb8b)[(jj + -1) * 0xae] == 0)) && (ww != 0)) &&
     ((&DAT_006adb8b)[(ww + -1) * 0xae] == 0)) {
    return 1;
  }
  if ((((&DAT_006adb22)[param_1 * 0xae] == 1) &&
       ((&DAT_006adb8b)[(pp + -1) * 0xae] == 0)) &&
      ((ww != 0 && ((&DAT_006adb8b)[(ww + -1) * 0xae] == 0)))) {
    return 1;
  }
  if ((((&DAT_006adb22)[param_1 * 0xae] == 2) &&
       ((&DAT_006adb8b)[(pp + -1) * 0xae] == 0)) &&
      ((&DAT_006adb8b)[(ww + -1) * 0xae] == 0)) {
    return 1;
  }
  return 0;
}
