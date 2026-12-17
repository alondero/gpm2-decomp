// MATCH: exact
// Oracle function at virtual address 0x0040e390. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT11(a, b) ((short)(((unsigned int)(unsigned char)(a) << 8) | (unsigned char)(b)))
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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_005caf60;
extern unsigned char DAT_0061b23c;
extern unsigned char DAT_0061b250;
extern unsigned char DAT_0061b258;
extern unsigned short DAT_006b4754;
extern int DAT_006ba640;
extern unsigned int DAT_00715090;
int FUN_00406830(int param_1,byte param_2);
int FUN_00406e20(byte param_1);
int FUN_00472f60(int param_1,int param_2);
int FUN_00473090(int param_1,int param_2,int param_3,int param_4);
int FUN_00481050(void);
int FUN_004b38b0(void);
int FUN_004b3bb0(void);
int FUN_00523390(void);
int FUN_005270a0(void);

void FUN_0040e390(void)

{
  switch(DAT_00715090) {
  case 0:
    DAT_005caf60 = 0;
    if ((DAT_006b4754 & 1) != 0) {
      if (DAT_006ba640 != 0) {
        FUN_00481050();
      }
      else {
        FUN_004b3bb0();
      }
    }
    else {
      DAT_005caf60 = 0xffffffff;
      (*(unsigned char *)((char *)&DAT_0061b23c + 0)) = 1;
      (*(unsigned char *)((char *)&DAT_0061b250 + 0)) = 0;
      (*(unsigned char *)((char *)&DAT_0061b258 + 0)) = 0;
      FUN_004b38b0();
    }
    FUN_00406e20(0);
    FUN_00523390();
    FUN_005270a0();
    break;
  case 1:
    if ((DAT_006b4754 & 1) != 0) {
      DAT_006b4754 = DAT_006b4754 & 0xfffe;
    }
    else {
      DAT_006b4754 = DAT_006b4754 | 1;
    }
    FUN_00472f60(DAT_00715090,2);
    FUN_00406830(DAT_00715090,0);
    break;
  case 2:
    if ((DAT_006b4754 & 2) != 0) {
      DAT_006b4754 = DAT_006b4754 & 0xfffd;
    }
    else {
      DAT_006b4754 = DAT_006b4754 | 2;
    }
    FUN_00473090(2,2,(DAT_006b4754 & 2) >> 1,2);
    FUN_00406830(2,0);
    break;
  case 3:
    if ((DAT_006b4754 & 0x100) != 0) {
      DAT_006b4754 = DAT_006b4754 & 0xfeff;
    }
    else {
      DAT_006b4754 = DAT_006b4754 | 0x100;
    }
    FUN_00473090(3,3,(DAT_006b4754 & 0x100) >> 8,2);
    FUN_00406830(3,0);
    break;
  }
}
