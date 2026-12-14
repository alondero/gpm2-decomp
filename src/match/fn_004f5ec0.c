// MATCH: exact
// Oracle function at virtual address 0x004f5ec0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0058ab10;
extern char DAT_0058abd4;
extern int DAT_00713d40;
extern int DAT_0071b33c;
int FUN_0044ead0(undefined4 param_1);
int FUN_004f60b0(int param_1,int param_2,int param_3,int param_4,int param_5,byte param_6);

void FUN_004f5ec0(void)

{
  RECT local_14;
  
  GetClientRect(DAT_00713d40,&local_14);
  if (((&DAT_0058abd4)[DAT_0071b33c * 0x555a] & 4) == 4) {
    FUN_0044ead0(0);
  }
  else {
    if (((&DAT_0058abd4)[DAT_0071b33c * 0x555a] & 1) == 1) {
      if (*(int *)(&DAT_0058ab10 + DAT_0071b33c * 4) != 0) {
        (**(code **)(&DAT_0058ab10 + DAT_0071b33c * 4))();
      }
      if (((&DAT_0058abd4)[DAT_0071b33c * 0x555a] & 8) == 8) {
        FUN_004f60b0(DAT_0071b33c,0,0,local_14.right - local_14.left,local_14.bottom - local_14.top,
                     0);
      }
    }
    else {
      FUN_004f60b0(DAT_0071b33c,0,0,local_14.right - local_14.left,local_14.bottom - local_14.top,0)
      ;
    }
  }
}
