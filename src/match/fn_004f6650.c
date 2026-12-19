// MATCH: exact
// Oracle function at virtual address 0x004f6650. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern unsigned char *DAT_00590102;
extern int DAT_00590106;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern int DAT_006f7380;
int FUN_0044ead0(int a1);
int FUN_004f58c0(int param_1);
int FUN_004f60b0(int param_1,int param_2,int param_3,int param_4,int param_5,byte param_6);
int FUN_004f86d0(unsigned int param_1);
int FUN_004f8830(void);
int FUN_0051ef20(int car);

void FUN_004f6650(void)

{
  int dd;
  int qq;
  RECT tt;
  int gg;
  int ww;
  int jj;
  int mm;
  int pp;
  
  dd = 1;
  pp = FUN_004f58c0(1);
  if ((0 < pp) && (*(int *)(&DAT_0058abc8 + pp * 0x555a) != 0)) {
    GetClientRect(*(HWND *)((int)&DAT_0058abcc + pp * 0x555a),&tt);
    tt.right = tt.right - tt.left;
    tt.bottom = tt.bottom - tt.top;
    qq = (int)DAT_00645d00;
    if ((DAT_00645fe0 == 0) && (FUN_0051ef20((int)DAT_00645fe2) == 1)) {
      qq = (int)DAT_00645fe2;
    }
    ww = (int)*(short *)(qq * 0x606 + DAT_00638ba8) -
               (tt.right / 4);
    gg = (int)*(short *)(qq * 0x606 + 2 + DAT_00638ba8) -
               (tt.bottom / 4);
    if (ww < 0) {
      ww = 0;
    }
    if (gg < 0) {
      gg = 0;
    }
    mm = tt.right / 2;
    jj = tt.bottom / 2;
    if (mm + ww >= 640) {
      ww = 0x280 - mm;
    }
    if (jj + gg >= 400) {
      gg = 400 - jj;
    }
    if (*DAT_00590102 == '\0') {
      if (FUN_004f86d0(0) == -1) {
        dd = 0;
      }
      FUN_0044ead0(0);
      if (dd != 0) {
        FUN_004f8830();
      }
    }
    DAT_006f7380 = DAT_00590106;
    FUN_004f60b0(pp,ww,gg,mm,jj,6);
    DAT_006f7380 = *(undefined4 *)((int)&DAT_00590106 + pp * 0x555a);
  }
}
