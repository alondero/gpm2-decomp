// MATCH: exact
// Oracle function at virtual address 0x004b2e70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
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
extern unsigned char DAT_005caf70;
extern unsigned char DAT_005cb0e0;
extern unsigned int DAT_0061b248;
extern unsigned int DAT_0061b254;
extern unsigned int DAT_0061b258;
extern unsigned short DAT_006b4754;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_007191ec;
extern unsigned char DAT_007191f8;
extern unsigned char DAT_007192c0;
extern unsigned int _DAT_005cb114;
extern char s_end_of_play_speech_007193c0[];
uint FUN_004b2f80(undefined4 param_1,char *param_2,undefined4 param_3);
int FUN_004b38b0(void);
int FUN_004b81e0(void);
int __stdcall sndPlaySoundA(int, int);
int strcpy();


void FUN_004b2e70(int param_1,int param_2)

{
  char local_68 [100];
  
  if ((DAT_006b4754 & 0x100) != 0) {
    if (((param_1 == DAT_005caf60) && (DAT_0061b258 == 0)) && (param_2 != -1)) {
      return;
    }
    if ((char)FUN_004b2f80(param_1,&DAT_005caf70,param_2) == '') {
      strcpy(local_68,&DAT_005caf70);
      strcpy(&DAT_007192c0,local_68);
      strcpy(&DAT_007191f8,local_68);
      DAT_0061b254 = 0;
      DAT_007191ec = DAT_0061b248;
      SetTimer(DAT_006e932c,0x47,100,(TIMERPROC)0x0);
      DAT_0061b258 = 0;
      FUN_004b38b0();
      _DAT_005cb114 = _DAT_005cb114 + -9;
      sndPlaySoundA(&DAT_005cb0e0,7);
    }
    DAT_005caf60 = param_1;
  }
  else {
    DAT_0061b258 = 0;
  }
  FUN_004b81e0(s_end_of_play_speech_007193c0);
}
