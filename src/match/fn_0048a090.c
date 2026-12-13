// MATCH: exact
// Oracle function at virtual address 0x0048a090. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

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

extern int DAT_00638ba8;
extern short DAT_00638bb0[];
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0066d189;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_00680f90;
extern unsigned char DAT_006907e0;
int FUN_0051f4e0(int param_1,int param_2);
int memset();

void FUN_0048a090(byte param_1)

{
  int qq;
  int dd;
  int tt;
  int gg;
  uint ww;
  int jj;
  int mm;
  int pp;
  
  mm = 0;
  jj = 0;
  gg = (int)*(short *)((uint)param_1 * 0x606 + 0x24 + DAT_00638ba8);
  tt = (int)*(short *)((uint)param_1 * 0x606 + 0x22 + DAT_00638ba8);
  ww = (uint)*(byte *)((uint)param_1 * 0x606 + 0x26 + DAT_00638ba8);
  pp = 0x82;
  *(undefined2 *)((uint)param_1 * 0x606 - -4 + DAT_00638ba8) = DAT_00638bb0[pp];
  pp = pp + 1;
  *(undefined2 *)((uint)param_1 * 0x606 + DAT_00638ba8) = DAT_00638bb0[pp];
  pp = pp + 1;
  *(undefined2 *)((uint)param_1 * 0x606 - -2 + DAT_00638ba8) = DAT_00638bb0[pp];
  pp = pp + 1;
  *(undefined2 *)((uint)param_1 * 0x606 - -10 + DAT_00638ba8) = DAT_00638bb0[pp];
  pp = pp + 1;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x66 + DAT_00638ba8) = DAT_00638bb0[pp];
  pp = pp + 1;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x62 + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x66 + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -6 + DAT_00638ba8) = 0x85;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x1a + DAT_00638ba8) = 0;
  for (dd = 0; dd < 4; dd = dd + 1) {
    if ((&DAT_0066d189)[dd] == '\0') {
      *(undefined1 *)((uint)param_1 * 0x606 + dd - -0x5e + DAT_00638ba8) = 0xff;
    }
    else {
      *(undefined *)((uint)param_1 * 0x606 + dd - -0x5e + DAT_00638ba8) =
           (&DAT_0066d189)[dd];
    }
  }
  FUN_0051f4e0(param_1,0);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4e8 + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4e6 + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4e8 + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4e4 + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4e6 + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4e2 + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4e4 + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4f0 + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4ee + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4f0 + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4ec + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4ee + DAT_00638ba8);
  *(undefined2 *)((uint)param_1 * 0x606 - -0x4ea + DAT_00638ba8) =
       *(undefined2 *)((uint)param_1 * 0x606 - -0x4ec + DAT_00638ba8);
  *(undefined2 *)(&DAT_00651256 + (uint)param_1 * 0xe) = 0;
  *(undefined2 *)(&DAT_00651258 + (uint)param_1 * 0xe) = 0;
  *(undefined2 *)(&DAT_0065125a + (uint)param_1 * 0xe) = 0;
  *(undefined2 *)(&DAT_0065125c + (uint)param_1 * 0xe) = 0;
  if ((DAT_0066dc37 == '\x02') && (*(short *)((uint)param_1 * 0x606 - -0x4fc + DAT_00638ba8) != 9999)
     ) {
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f4 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x4fc + DAT_00638ba8);
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f6 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x4fe + DAT_00638ba8);
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f8 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x500 + DAT_00638ba8);
  }
  else {
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f8 + DAT_00638ba8) = 9999;
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f6 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x4f8 + DAT_00638ba8);
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f4 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x4f6 + DAT_00638ba8);
    *(undefined2 *)((uint)param_1 * 0x606 - -0x4f2 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 - -0x4f4 + DAT_00638ba8);
  }
  for (qq = 0; qq < 6; qq = qq + 1) {
    *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8) =
         *(undefined2 *)(&DAT_00680f90 + gg * 0x24 + qq * 2 + ww * 0xc);
    *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x52 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x3a + DAT_00638ba8);
    *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8) =
         *(undefined2 *)(&DAT_006907e0 + gg * 0x24 + qq * 2 + ww * 0xc);
    *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x46 + DAT_00638ba8) =
         *(undefined2 *)((uint)param_1 * 0x606 + qq * 2 - -0x2e + DAT_00638ba8);
  }
  *(ushort *)((uint)param_1 * 0x606 - -0xc + DAT_00638ba8) = (ushort)param_1;
  *(ushort *)((uint)param_1 * 0x606 - -0x10 + DAT_00638ba8) = (ushort)param_1;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x12 + DAT_00638ba8) = 0xffff;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x2c + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x28 + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x80 + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x6c + DAT_00638ba8) = 0;
  *(undefined2 *)((uint)param_1 * 0x606 - -0x7c + DAT_00638ba8) = 0;
  memset((void *)((uint)param_1 * 0x606 + DAT_00638ba8 + 0x82),0,0xdc);
  memset((void *)((uint)param_1 * 0x606 + DAT_00638ba8 + 0x2b2),0,0xdc);
}
