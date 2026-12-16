// MATCH: exact
// Oracle function at virtual address 0x004b3770. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define mciGetErrorStringA mciGetErrorStringA_hidden
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
typedef DWORD MCIERROR;
typedef unsigned long DWORD_PTR;
#undef mciGetErrorStringA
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
extern unsigned short DAT_007191f4;
extern char s_waveaudio_00719478[];
int FUN_004b38b0(void);
int __stdcall mciGetErrorStringA(int, int, int);
int __stdcall mciSendCommandA(int, int, int, int);

MCIERROR FUN_004b3770(int param_1,undefined4 param_2,undefined4 param_3)

{
  struct frame {
    undefined1 local_f0 [4];
    int local_ec;
    char *local_e8;
    undefined4 local_e4;
    undefined4 gap_dc;
    undefined4 local_dc;
    undefined4 local_d8;
    undefined4 gap_d0;
    CHAR local_d0 [199];
    undefined1 pad_5;
    MCIERROR local_8;
  } f;
  
  Sleep(3);
  FUN_004b38b0();
  if (DAT_007191f4 == 0) {
    f.local_e8 = s_waveaudio_00719478;
    f.local_e4 = param_3;
    f.local_8 = mciSendCommandA(0,0x803,0x2200,(DWORD_PTR)f.local_f0);
    if (f.local_8 != 0) {
      mciGetErrorStringA(f.local_8,f.local_d0,200);
      return f.local_8;
    }
    else {
      DAT_007191f4 = f.local_ec;
    }
  }
  f.local_dc = param_2;
  if ((param_1 & 1) != 0) {
    f.local_d8 = DAT_0061b230;
  }
  else {
    f.local_d8 = 0;
  }
  Sleep(3);
  f.local_8 = mciSendCommandA((uint)DAT_007191f4,0x806,1,(DWORD_PTR)&f.local_dc);
  if (f.local_8 != 0) {
    DAT_0061b23c = 0;
    mciGetErrorStringA(f.local_8,f.local_d0,200);
    return f.local_8;
  }
  else {
    DAT_0061b23c = 1;
  }
  Sleep(3);
  return 0;
}
