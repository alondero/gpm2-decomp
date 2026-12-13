// MATCH: exact
// Oracle function at virtual address 0x004449f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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

extern unsigned char DAT_0069c880;
extern unsigned char DAT_0069c882;
extern unsigned char DAT_0069c910;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006b4700;
extern unsigned char DAT_006b4710;
extern unsigned char DAT_006b472c;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00713d40;
extern unsigned char DAT_00717268;
extern unsigned char DAT_0071726c;
extern unsigned char DAT_00717270;
extern unsigned char DAT_00717274;
extern unsigned char DAT_00717278;
extern unsigned char DAT_0071727c;
extern unsigned char DAT_00717280;
extern unsigned char DAT_00717284;
extern char s_cfgmain_edy_0071725c[];
extern char s_general_edy_00717250[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_00444ce0(void);
int FUN_00444d80(void);
int FUN_00444db0(void);
int FUN_00444df0(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
undefined4 FUN_004f78a0(int param_1,undefined4 param_2,char *param_3,uint param_4,undefined4 param_5, undefined4 param_6,undefined4 param_7);
int FUN_004f7d80(int param_1,undefined4 param_2);
int strcpy();

void FUN_004449f0(void)

{
  struct {
    RECT rect;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    int local_8;
  } frame;
  
  for (frame.local_18 = 0; frame.local_18 < 0xb; frame.local_18 = frame.local_18 + 1) {
    *(undefined2 *)(&DAT_0069c880 + frame.local_18 * 4) = *(undefined2 *)(&DAT_006b4710 + frame.local_18 * 2);
    *(undefined2 *)(&DAT_0069c882 + frame.local_18 * 4) = *(undefined2 *)(&DAT_006b472c + frame.local_18 * 2);
  }
  strcpy(&DAT_0069c910,&DAT_006b4700);
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_general_edy_00717250,DAT_006dc704,0x14a0);
  FUN_00403340(s_cfgmain_edy_0071725c,DAT_006dc704 + 0x14a0,0xce40);
  FUN_0044e0e0(FUN_00444ce0,FUN_00444db0,FUN_00407550);
  FUN_0044e980(0,0,0xf,0x280,0x1cc);
  FUN_0044ead0(0);
  FUN_004f7d80(0,DAT_006e932c);
  GetWindowRect(GetDesktopWindow(),&frame.rect);
  if (0x280 < frame.rect.right) {
    GetWindowRect(DAT_006e932c,&frame.rect);
    frame.local_10 = frame.rect.bottom + 2;
    frame.local_14 = ((frame.rect.right - frame.rect.left) - 0x23a >> 1) + frame.rect.left;
  }
  else {
    frame.local_10 = 0;
    frame.local_14 = frame.local_10;
  }
  frame.local_c = 0x232;
  frame.local_8 = 0x35;
  if (FUN_004f78a0(10,&frame.local_14,0,0xd4,FUN_00444d80,FUN_00444df0,FUN_00407550) != 0) {
    FUN_00450010(0);
    FUN_0044e240(0,&DAT_00717268,5,5,0,0x20,0,0xd,0x81);
    FUN_0044e240(0,&DAT_0071726c,0x4b,5,0,0x31,0,3,0x81);
    FUN_0044e240(0,&DAT_00717270,0x91,5,0,0x32,0,5,0x81);
    FUN_0044e240(0,&DAT_00717274,0xd7,5,0,0x33,0,7,0x81);
    FUN_0044e240(0,&DAT_00717278,0x11d,5,0,0x34,0,9,0x81);
    FUN_0044e240(0,&DAT_0071727c,0x163,5,0,0x35,0,0xb,0x81);
    FUN_0044e240(0,&DAT_00717280,0x1ef,5,0,0x400d,0,1,0x81);
    FUN_0044e240(0,&DAT_00717284,0x1a9,5,0,0x401b,0,0xf,0x81);
  }
  FUN_0044ead0(0);
  FUN_004f7d80(1,DAT_00713d40);
  SetWindowPos(DAT_00713d40,(HWND)0xffffffff,0,0,0,0,0xb);
  DAT_0069c994 = 0xffffffff;
}
