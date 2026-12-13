// MATCH: exact
// Oracle function at virtual address 0x004b2de0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
#undef mciSendCommandA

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

extern unsigned int DAT_0061b230;
extern unsigned int DAT_0061b23c;
extern unsigned int DAT_0061b258;
extern unsigned short DAT_006b4754;
extern unsigned short DAT_007191f4;
extern char s_play_fx_sample_007193b0[];
int FUN_004b3690(undefined4 param_1,LPCSTR param_2);
int FUN_004b81e0(void);
int __stdcall mciSendCommandA(int, int, int, int);

void FUN_004b2de0(undefined4 param_1,int param_2)

{
  struct {
    int pad_low;
    int result;
    int command;
    int pad_high;
  } s;

  if ((DAT_006b4754 & 2) != 0) {
    if (DAT_0061b23c != 0) {
      param_2 = 1;
    }
    else {
      param_2 = 0;
    }
    s.command = 2;
    mciSendCommandA((uint)DAT_007191f4,0x814,2,0);
    DAT_0061b230 = s.result;
    DAT_0061b258 = 1;
    FUN_004b81e0(s_play_fx_sample_007193b0);
    FUN_004b3690(param_2,param_1);
  }
}
