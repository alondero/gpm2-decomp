// MATCH: exact
// Oracle function at virtual address 0x004f6ac0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern int DAT_005b01f8;
extern short DAT_00645d00;
extern int DAT_0071b33c;
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004a1450(void);
int FUN_004f58c0(int param_1);
int FUN_004f6ce0(void);
int FUN_004f7070(int param_1,int param_2);
int FUN_004f86d0(int param_1);
int FUN_004f8830(void);

void FUN_004f6ac0(void)

{
  int pp;
  int mm;
  
  pp = FUN_004f58c0(7);
  mm = 1;
  if (pp != -1) {
    if (FUN_004f86d0(pp) == -1) {
      mm = 0;
    }
    if ((*(int *)(&DAT_0058abc8 + DAT_0071b33c * 0x555a) != 0) &&
       (*(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) != 0)) {
      FUN_004a1450();
      FUN_00427b70(0x1a,0x22,0x108,0x8a,10);
      DAT_005b01f8 = 0;
      FUN_004f6ce0();
      FUN_004f7070((int)DAT_00645d00,0xe0,0);
    }
    if (mm != 0) {
      FUN_004f8830();
    }
  }
}
