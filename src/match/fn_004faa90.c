// MATCH: exact
// Oracle function at virtual address 0x004faa90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#pragma intrinsic(memset)

extern int DAT_00589fe0;
extern unsigned int DAT_00713cf0;
int FUN_00407920();
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(int a1, int a2, int a3, int a4);
int FUN_0044ead0(int a1);
int FUN_0049d850(int p1,int row,int width,int height);

void FUN_004faa90(void)

{
  int ww;
  int mm;
  int jj;
  int pp [64];
  
  pp[0] = 0;
  pp[1] = 1;
  pp[2] = 2;
  pp[3] = 3;
  pp[4] = 4;
  pp[5] = 5;
  pp[6] = 6;
  pp[7] = 7;
  pp[8] = 0xffffffff;
  pp[9] = 0;
  pp[10] = 1;
  pp[0xb] = 3;
  pp[0xc] = 4;
  pp[0xd] = 6;
  pp[0xe] = 7;
  pp[0xf] = 0xffffffff;
  pp[0x10] = 0xffffffff;
  pp[0x11] = 0xffffffff;
  pp[0x12] = 0;
  pp[0x13] = 2;
  pp[0x14] = 4;
  pp[0x15] = 6;
  pp[0x16] = 0xffffffff;
  pp[0x17] = 0xffffffff;
  pp[0x18] = 0xffffffff;
  pp[0x19] = 0xffffffff;
  pp[0x1a] = 0xffffffff;
  pp[0x1b] = 0;
  pp[0x1c] = 6;
  pp[0x1d] = 0xffffffff;
  pp[0x1e] = 0xffffffff;
  pp[0x1f] = 0xffffffff;
  pp[0x20] = 0xffffffff;
  pp[0x21] = 0xffffffff;
  pp[0x22] = 0xffffffff;
  pp[0x23] = 0;
  pp[0x24] = 0xffffffff;
  pp[0x25] = 0xffffffff;
  pp[0x26] = 0xffffffff;
  pp[0x27] = 0xffffffff;
  memset(pp + 0x28,0,0x18 * 4);
  FUN_0049d850(0x113,0x4c,0x40,0x40);
  if (DAT_00589fe0 < 5) {
    for (mm = 0; mm < 8; mm = mm + 1) {
      for (ww = 0; ww < 8; ww = ww + 1) {
        jj = DAT_00713cf0 + 0x1000;
        jj = jj +
                     *(int *)((int)pp + (DAT_00589fe0 * 8) * 4 + ww * 4) * 0x40 + mm * 0x200;
        if (((int (*)[8])pp)[DAT_00589fe0][ww] >= 0) {
          FUN_004091c0(0,0x113,mm * 8 + ww + 0x4c,0x40,1,(char *)jj);
        }
      }
    }
  }
  else if (DAT_00589fe0 < 10) {
    for (mm = 0; mm < 8; mm = mm + 1) {
      for (ww = 0; ww < 8; ww = ww + 1) {
        jj = DAT_00713cf0;
        jj = jj +
                     ((int (*)[8])pp)[9 - DAT_00589fe0][ww] * 0x40 + mm * 0x200;
        if (((int (*)[8])pp)[9 - DAT_00589fe0][ww] >= 0) {
          FUN_004091c0(0,0x113,mm * 8 + ww + 0x4c,0x40,1,(char *)jj);
        }
      }
    }
  }
  else {
    FUN_00407920();
    FUN_0044ead0(0);
  }
  DAT_00589fe0 = DAT_00589fe0 + 1;
  FUN_0044d6a0(0x113,0x4c,0x40,0x40);
}
