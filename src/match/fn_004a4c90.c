// MATCH: exact
// Oracle function at virtual address 0x004a4c90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned char DAT_0066d1b4;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern int DAT_0069c994;
extern unsigned short DAT_0069cf0e;
extern short DAT_0069eb24;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006b4756;
extern unsigned char DAT_006b65f0;
extern unsigned short DAT_006dc7e0;
extern unsigned int DAT_006e932c;
extern int DAT_00717610;
int FUN_0040b0a0(void);
int FUN_00448530(void);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_00472f60(int param_1,int param_2);
int FUN_004a4ed0(void);
int FUN_004de950(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00532960(int param_1,int param_2,int param_3,int param_4,int param_5);

void FUN_004a4c90(void)

{
  int jj;
  undefined4 mm [8];
  int pp;
  
  pp = 0;
  switch (DAT_00717610) {
  case 0:
    break;
  case 1:
      if (DAT_0069c994 == 1) {
        DAT_0066dc37 = 0;
        if (DAT_0057b2ee != 0) {
          DAT_006dc7e0 = (undefined2)DAT_0057b2e6;
        }
        FUN_00448530();
        FUN_0040b0a0();
      }
      else if (DAT_0069c994 == 2) {
        *(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)((undefined4 *)(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94));
        FUN_004de950();
      }
      else {
        if (DAT_0057b2ee != 0) {
          if (DAT_0057b2e6 == 0) {
            FUN_00532960(1,0,0x6c,DAT_006b4756,DAT_0066dc37);
          }
          else if ((DAT_0057b2ee == 2) && (DAT_0057b2e6 != 0)) {
            SetTimer(DAT_006e932c,0x1e,4000,(TIMERPROC)0x0);
          }
        }
        FUN_004a4ed0();
        DAT_0066dc37 = 1;
      }
    break;
  case 2:
      FUN_00448530();
      FUN_0040b0a0();
    break;
  default:
      pp = DAT_00717610 + -3;
      DAT_006b4756 = DAT_006b4756 ^ (1 << pp);
      FUN_00472f60(DAT_00717610,2);
      FUN_0044eb90(DAT_00717610,0);
      if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
        mm[0] = 0;
        mm[1] = 0x72;
        mm[2] = (uint)DAT_006b4756;
        mm[3] = (uint)DAT_0066dc37;
        for (jj = 1; jj < (DAT_0057b2ea + 0); jj = jj + 1) {
          if ((&DAT_0066d1b4)[jj] != '\0') {
            FUN_00506c40(0x33,0,jj,0,mm,0x20);
          }
        }
      }
    break;
  }
}
