// MATCH: exact
// Oracle function at virtual address 0x00494890. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0054dfb0;
extern unsigned int DAT_0054e134;
extern unsigned int DAT_00638ba8;
extern char DAT_00645de0;
extern unsigned char DAT_0066dc37;
extern short DAT_006811a0;
extern unsigned char DAT_0069f051;
extern char DAT_006adb2c;
extern unsigned char DAT_006adb35;
extern char DAT_006adb36;
extern unsigned char DAT_006b4780;
int rand();

int FUN_00494890(int param_1)

{
  int mm;
  int ww;
  int tt;
  unsigned short *jj;
  int pp;
  
  ww = (int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8);
  jj = (unsigned short *)(&DAT_006b4780 +
      (uint)*(byte *)(param_1 * 0x606 + 0x26 + DAT_00638ba8) * 0x90 + ww * 0x1b0);
  if (DAT_0066dc37 == '\x05') {
    if ((*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 1) &&
       (5 < *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8))) {
      if (4000 < *(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8)) {
        *(undefined2 *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) = 4000;
        return (int)*(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8);
      }
    }
    else if ((*(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) == 1) &&
            ((int)*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) <
             *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) * 0x32 + 700)) {
      *(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) =
           10000 - *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) * 100;
      return (int)*(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8);
    }
  }
  else if (DAT_0066dc37 == '\x04') {
    if ((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 0) ||
       (*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) < 700)) {
      mm = 10000 - *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) * 300;
    }
    else {
      mm = 7000;
    }
    if ((0 < *(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8)) &&
       ((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 0 ||
        (*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) < 1000)))) {
      pp = 1;
      if ((DAT_0054dfb0 != 0) &&
         (*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) + -1 ==
          (int)*(short *)(DAT_0054e134 * 0x606 + 0x502 + DAT_00638ba8))) {
        pp = 2;
      }
      if (!(0 < (int)*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) - pp)) {
      }
      else {
        for (tt = 0; tt < 0x26; tt = tt + 1) {
          if ((int)*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) - pp ==
              (int)*(short *)(tt * 0x606 + 0x502 + DAT_00638ba8)) break;
        }
        if (8 < *(byte *)(tt * 0x606 + 0x514 + DAT_00638ba8)) {
          pp = pp + 1;
          if (!(0 < (int)*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) - pp)) goto LAB_00494e88;
          for (tt = 0; tt < 0x26; tt = tt + 1) {
            if ((int)*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) - pp ==
                (int)*(short *)(tt * 0x606 + 0x502 + DAT_00638ba8)) break;
          }
        }
        if (((&DAT_00645de0)[tt] == '\0') && (tt < 0x26)) {
          if (*(short *)((0 + tt) * 0x606 + 0x1a + DAT_00638ba8) ==
              *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8)) {
            if ((int)*(short *)(tt * 0x606 + 4 + DAT_00638ba8) <=
                *(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) + 0x30) {
              mm = 0;
            }
          }
          else if (*(short *)((0 + tt) * 0x606 + 0x1a + DAT_00638ba8) <
                   *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8)) {
            mm = 0;
          }
          else if ((int)*(short *)(tt * 0x606 + 4 + DAT_00638ba8) + DAT_006811a0 * 2 <=
                   *(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) + 0x30) {
            mm = 0;
          }
        }
      }
    }
LAB_00494e88:
    *(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) = mm;
    return (int)*(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8);
  }
  mm = (int)*(short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8);
  if ((*(byte *)(param_1 * 0x606 + 0x534 + DAT_00638ba8) == '\0') &&
     ((jj[10] & 2) != 0)) {
    mm += (int)((uint)(byte)(&DAT_0069f051)[ww * 0xe78] * 100 + 500);
  }
  mm += *(short *)(param_1 * 0x606 + 0x532 + DAT_00638ba8);
  if ((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) < 1)) {
    mm -= 0x514;
  }
  if ((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 1)) {
    mm -= 800;
  }
  if (((DAT_0066dc37 == '\x05') && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 2)) &&
     (2 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) {
    mm -= 400;
  }
  if (*(short *)(param_1 * 0x606 + 0x7a + DAT_00638ba8) == 1) {
    switch((&DAT_006adb2c)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae]) {
    case 0:
      mm -= 1000;
      break;
    case 1:
      mm -= 500;
      break;
    case 2:
      mm -= 200;
      break;
    case 3:
      mm -= 100;
      break;
    default:
      break;
    }
  }
  if ((1 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) &&
     ((*(short *)(param_1 * 0x606 + 0x6c + DAT_00638ba8) == 0x71 ||
      (*(short *)(param_1 * 0x606 + 0x6c + DAT_00638ba8) == 0x72)))) {
    mm += (char)(&DAT_006adb35)
                              [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] * 100;
  }
  if (((&DAT_006adb36)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] == '\0') &&
     (1 < *(byte *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) {
    mm -= 500;
  }
  if (*(byte *)(param_1 * 0x606 + 0x16 + DAT_00638ba8) == '\x04') {
    mm += 500;
    if ((((rand() * 1000) / 0x7fff) == 0) && (*(byte *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) < 2)) {
      *(undefined1 *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 2;
    }
  }
  if (mm < 3000) {
    mm = 4000;
  }
  return mm;
}
