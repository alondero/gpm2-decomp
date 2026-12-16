// MATCH: exact
// Oracle function at virtual address 0x00526e60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d00;
extern char DAT_0069f621;
extern char DAT_0069f622;
extern char DAT_0069f623;
int FUN_004a1f20(int param_1,int param_2);
int FUN_00507f90(undefined4 param_1);
int FUN_00508fc0(undefined4 param_1,void *param_2,size_t param_3,int param_4);
int FUN_0050bb50(undefined4 param_1,int param_2);

void FUN_00526e60(void)

{
  undefined1 dd [44];
  undefined1 *tt;
  int gg;
  int ww;
  int jj;
  int mm;
  int pp;
  
  mm = (int)DAT_00645d00;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
  }
  else {
    for (ww = 0; ww < 0xd; ww = ww + 1) {
      pp = 2;
      for (jj = 0; jj < 3; jj = jj + 1) {
        pp = FUN_0050bb50(ww,pp);
        if (pp == 2) {
          gg = -1;
        }
        else {
          DAT_00645d00 = -1;
          gg = FUN_004a1f20(pp,ww);
          if ((jj != 0) && ((char)(&DAT_0069f621)[ww * 0xe78] == gg)) {
            gg = -1;
          }
        }
        (&DAT_0069f621)[ww * 0xe78 + jj] = (undefined1)gg;
      }
    }
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
      tt = dd;
      for (ww = 0; ww < 0xe; ww = ww + 1) {
        *tt = (&DAT_0069f621)[ww * 0xe78];
        tt = tt + 1;
        *tt = (&DAT_0069f622)[ww * 0xe78];
        tt = tt + 1;
        *tt = (&DAT_0069f623)[ww * 0xe78];
        tt = tt + 1;
      }
      FUN_00508fc0(0x3b,dd,0x2a,0);
      FUN_00507f90(0x5dc);
    }
    DAT_00645d00 = (short)mm;
  }
}
