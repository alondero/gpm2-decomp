// MATCH: exact
// Oracle function at virtual address 0x004abdd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_00638ba8;
extern int DAT_0065123c;
extern char DAT_0066d1cc;
extern char DAT_006adb20;
extern int DAT_0071879c;
extern int DAT_007191ec;
int FUN_004a0a20(int param_1);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int rand();

void FUN_004abdd0(int param_1)

{
  int iVar1;
  
  if ((DAT_007191ec == 0) && ((rand() * 7) / 0x7fff == 0)) {
    if (DAT_0065123c < param_1) {
      iVar1 = FUN_004a0a20(DAT_0065123c);
      if (DAT_0071879c == iVar1) {
        DAT_0071879c = -1;
        DAT_0065123c = param_1;
        DAT_0066d1cc = 2;
      }
      else {
        DAT_0071879c = iVar1;
        FUN_004b4010(0x48,0,4,DAT_0065123c,
                     (int)(char)(&DAT_006adb20)
                                [*(short *)(iVar1 * 0x606 - -0x22 + DAT_00638ba8) * 0xae],0,0);
        DAT_0065123c = DAT_0065123c + 1;
      }
    }
    else {
      DAT_0065123c = param_1;
      DAT_0066d1cc = 2;
    }
  }
}
