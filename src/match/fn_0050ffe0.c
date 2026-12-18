// MATCH: exact
// Oracle function at virtual address 0x0050ffe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00651254;
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0069cbb0;
int FUN_00522ca0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);

void FUN_0050ffe0(void)

{
  int kk;
  int nn;
  int qq;
  int aa;
  int tt;
  int dd;
  int ww[39];
  int gg[39];
  int jj;
  int mm[3];
  int pp[39];
  
  dd = 0;
  for (aa = 0; aa < 0x27; aa = aa + 1) {
    ww[aa] = aa;
    if ((*(unsigned char *)(aa * 0x606 + 0x514 + DAT_00638ba8) == '\x05') ||
       (*(unsigned char *)(aa * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
      kk = true;
    }
    else {
      kk = false;
    }
    if (!kk) {
      gg[aa] = -3;
      pp[aa] = -3;
    }
    else {
      dd = dd + 1;
      gg[aa] =
           (0 + (*(short *)(&DAT_0065125a + aa * 0xe) * 1)) * 100 +
           (0 + (*(short *)(&DAT_00651256 + aa * 0xe) * 1)) * 360000 +
           (int)(*(short *)(&DAT_0065125c + aa * 0xe) * 1) / 100 +
           *(short *)(&DAT_00651258 + aa * 0xe) * 6000;
      gg[aa] =
           gg[aa] + *(short *)(aa * 0x606 + 0xc + DAT_00638ba8) * 20000;
      pp[aa] = (int)*(short *)(&DAT_00651254 + aa * 0xe);
    }
  }
  for (aa = 0; aa < 0x26; aa = aa + 1) {
    for (qq = 0; qq < 0x26; qq = qq + 1) {
      if (pp[qq + 1] > pp[qq]) {
        tt = gg[qq + 1];
        gg[qq + 1] = gg[qq];
        gg[qq] = tt;
        jj = pp[qq + 1];
        pp[qq + 1] = pp[qq];
        pp[qq] = jj;
        jj = ww[qq + 1];
        ww[qq + 1] = ww[qq];
        ww[qq] = jj;
        continue;
      }
      if ((pp[qq + 1] == pp[qq]) &&
          (gg[qq + 1] < (gg[qq] + 0))) {
        tt = gg[qq + 1];
        gg[qq + 1] = gg[qq];
        gg[qq] = tt;
        jj = pp[qq + 1];
        pp[qq + 1] = pp[qq];
        pp[qq] = jj;
        jj = ww[qq + 1];
        ww[qq + 1] = ww[qq];
        ww[qq] = jj;
        continue;
      }
    }
  }
  jj = ww[0];
  *(undefined2 *)(jj * 0x606 + 0x4ea + DAT_00638ba8) = 2;
  *(undefined2 *)(jj * 0x606 + 0x4ec + DAT_00638ba8) = 0;
  *(undefined2 *)(jj * 0x606 + 0x4ee + DAT_00638ba8) = 0;
  *(undefined2 *)(jj * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
  for (aa = 0; aa < dd; aa = aa + 1) {
    nn = ww[aa];
    if ((aa != 0) &&
       (*(unsigned char *)((nn + 0) * 0x606 + 0x21 + DAT_00638ba8) ==
        *(unsigned char *)(jj * 0x606 + 0x21 + DAT_00638ba8))) {
      *(undefined2 *)(nn * 0x606 + 0x4ea + DAT_00638ba8) = 2;
      *(undefined2 *)(nn * 0x606 + 0x4ec + DAT_00638ba8) = 0;
      *(undefined2 *)(nn * 0x606 + 0x4ee + DAT_00638ba8) = 0;
      *(undefined2 *)(nn * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
    }
    FUN_00522ca0(&DAT_0069cbb0,nn,(int)*(short *)(nn * 0x606 + 0x4ea + DAT_00638ba8),
                 (int)*(short *)(nn * 0x606 + 0x4ec + DAT_00638ba8),
                 (int)*(short *)(nn * 0x606 + 0x4ee + DAT_00638ba8),
                 (int)*(short *)(nn * 0x606 + 0x4f0 + DAT_00638ba8),
                 *(undefined1 *)(nn * 0x606 + 0x21 + DAT_00638ba8));
  }
}
