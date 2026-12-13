// MATCH: exact
// Oracle function at virtual address 0x004f7710. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_0071b33c;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_0049d8e0(void);
int FUN_0049dce0(void);
int FUN_0049fc90(void);
int FUN_004a1450(void);
int FUN_004f58c0(int param_1);

void FUN_004f7710(void)

{
  int local_10[4];
  
  local_10[3] = FUN_004f58c0(6);
  if (((local_10[3] != -1) && (*(int *)(&DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0)) &&
     (*(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) != 0)) {
    FUN_0049d850(0,0,0x13a,0xe2);
    FUN_004a1450();
    FUN_00427b70(0x1a,0x22,0x108,0x8a,0xb);
    if (((DAT_0066dc37 == 1) || (DAT_0066dc37 == 3)) || (DAT_0066dc37 == 4)) {
      LoadStringA((&DAT_006f7348)[0],DAT_0066dc37 + 0x261,&DAT_006dace0,0xff);
      local_10[1] = (int)&DAT_006dace0;
      local_10[2] = FUN_00407d40(local_10[1],10);
      DAT_006dd4f8 = 10;
      LoadStringA(DAT_006f7348,DAT_0066dc37 + 0x261,&DAT_006dace0,0xff);
      local_10[0] = (int)&DAT_006dace0;
      FUN_004039a0(local_10[0],0x9d - local_10[2] / 2,0x5a,10);
    }
    else {
      FUN_0049d8e0();
      if (DAT_0066dc37 == 2) {
        FUN_0049dce0();
      }
      else {
        FUN_0049fc90();
      }
    }
  }
}
