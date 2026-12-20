// MATCH: partial (masked 82.4%, 28 differ)
// Oracle function at virtual address 0x004ab2b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00645fca;
extern short DAT_0064604c;
extern char DAT_006b1ca0;
extern char DAT_006b1ca2;
extern unsigned char DAT_006b1ca4;
extern short DAT_006b1ca8;
extern short DAT_006b1caa;
extern short DAT_006b1cac;
extern char DAT_006b1cb2;
extern short DAT_006b1fac;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);


void FUN_004ab2b0(void)

{
  int local_170;
  char local_162;
  undefined1 local_150;
  undefined1 local_14f;
  undefined1 local_14e;
  undefined1 local_14d;
  char local_14c;
  char local_14b;
  undefined2 local_14a;
  undefined1 auStack_148 [6];
  undefined2 auStack_142 [157];
  int local_8;
  
  local_170 = 0;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    for (local_170 = 0; local_170 < DAT_006b1fac; local_170 = local_170 + 1) {
      auStack_148[local_170 * 8] = *(undefined1 *)(&DAT_006b1ca2 + local_170 * 0xd);
      auStack_148[local_170 * 8 + 1] = (&DAT_006b1ca4)[local_170 * 0x1a];
      auStack_148[local_170 * 8 + 4] = (&DAT_006b1ca8)[local_170 * 0x1a];
      auStack_148[local_170 * 8 + 5] = (&DAT_006b1caa)[local_170 * 0x1a];
      auStack_142[local_170 * 4] = (&DAT_006b1cac)[local_170 * 0xd];
      auStack_148[local_170 * 8 + 2] = *(undefined1 *)(&DAT_006b1ca0 + local_170 * 0xd);
      auStack_148[local_170 * 8 + 3] = *(undefined1 *)(&DAT_006b1cb2 + local_170 * 0xd);
    }
    local_8 = (((int)DAT_006b1cac + (_DAT_006b1ca8 * 0x3c + (int)_DAT_006b1caa) * 1000) * 0x6b) /
              100;
    local_14c = (char)(local_8 / 60000);
    local_162 = (char)(local_8 / 1000) + local_14c * -0x3c;
    local_14a = (undefined2)(local_8 % 1000);
    local_150 = (undefined1)DAT_006b1fac;
    local_14f = DAT_00645fca;
    local_14d = DAT_0064604c;
    local_14e = 1;
    local_14b = local_162;
    FUN_00506c40(0x1a,0,0xfe,0,&local_150,DAT_006b1fac * 8 + 8);
  }
}
