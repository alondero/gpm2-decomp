// MATCH: exact
// Oracle function at virtual address 0x005250f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern char DAT_00638d00;
extern short DAT_006811a0;
extern short DAT_006811a6;
extern char DAT_006811a8;
extern char DAT_006811ac;
extern char DAT_006f7390;
extern char s_L_pos____d_0071c470[];
extern char s_R_pos____d_0071c47c[];
extern char s_Total____d_0071c488[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_005250f0(int param_1)

{
  char local_24 [32];
  
  if (param_1 != 0) {
    FUN_0049d850(0x14,0x73,0x6e,0x46);
  }
  FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7],0x14,0x73,8,8,&DAT_00638d00);
  FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7],0x14,0x91,8,8,&DAT_00638d00);
  FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfac * 7],0x28,0x73,8,8,&DAT_00638d00);
  FUN_004091c0((int)(short)(&DAT_006811a6)[DAT_0054dfc8 * 7],0x28,0x91,8,8,&DAT_00638d00);
  FUN_004037b0((int)*(short *)(&DAT_006811a8 + DAT_0054dfac * 0xe),0x3c,0x73,0);
  FUN_004037b0((int)*(short *)(&DAT_006811a8 + DAT_0054dfc8 * 0xe),0x3c,0x91,0);
  FUN_004091c0(*(short *)(&DAT_006811ac + DAT_0054dfac * 0xe) != 0,100,0x73,0x14,0x14,&DAT_006f7390)
  ;
  FUN_004091c0(*(short *)(&DAT_006811ac + DAT_0054dfc8 * 0xe) != 0,100,0x91,0x14,0x14,&DAT_006f7390)
  ;
  sprintf(local_24,s_L_pos____d_0071c470,DAT_0054dfac);
  FUN_004039a0(local_24,0x14,0xa7,0);
  sprintf(local_24,s_R_pos____d_0071c47c,DAT_0054dfc8);
  FUN_004039a0(local_24,0x78,0xa7,0);
  sprintf(local_24,s_Total____d_0071c488,(int)DAT_006811a0);
  FUN_004039a0(local_24,0xdc,0xa7,0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x14,0x73,200,100);
  }
}
