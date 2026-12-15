// MATCH: exact
// Oracle function at virtual address 0x004b3530. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_005caf60;
extern unsigned int DAT_0061b258;
extern unsigned short DAT_006b4754;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s_end_play_music_sample_00719448[];
extern char s_play_music_sample__early_exit_00719428[];
int FUN_004b3690(undefined4 param_1,LPCSTR param_2);
int FUN_004b81e0(void);
int strcpy();

void FUN_004b3530(int param_1)

{
  int ff;
  char local_18 [20];
  
  param_1 = param_1 > 0 ? param_1 : 0;
  if ((DAT_006b4754 & 1) != 0) {
    if ((param_1 + 0 == DAT_005caf60) && (DAT_0061b258 == 0)) {
      FUN_004b81e0(s_play_music_sample__early_exit_00719428);
      return;
    }
    DAT_0061b258 = 1;
    LoadStringA(DAT_006f7348,param_1 + 16999,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    strcpy(local_18,ff);
    FUN_004b3690(0,local_18);
    DAT_005caf60 = param_1;
  }
  else {
    DAT_0061b258 = 0;
  }
  FUN_004b81e0(s_end_play_music_sample_00719448);
}
