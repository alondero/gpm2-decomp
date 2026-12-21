// MATCH: partial (masked 94.9%, 6 differ)
// Oracle function at virtual address 0x0044d760. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define malloc malloc_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef malloc
#undef strchr
#undef strcpy
#undef strlen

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

extern int DAT_0057b2ee;
extern unsigned int DAT_006973d4;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00715000;
int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4);
int FUN_00505030(char *copy,char *title);
int malloc();
int strchr();
int strcpy();
int strlen();

undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4)

{
  char *_Dest;
  char *pcVar3;
  undefined4 uVar4;
  
  if (DAT_00715000 != (HWND)0x0) {
    SetWindowLongA(DAT_00715000,-4,DAT_006973d4);
    SendMessageA(DAT_00715000,0x112,0xf060,0);
    DAT_00715000 = (HWND)0x0;
  }
  if ((DAT_0057b2ee != 0) && (((ushort)param_4 & 0xf) == 0)) {
    _Dest = malloc(strlen(param_3) + strlen(param_2) + 2);
    strcpy(_Dest,param_2);
    pcVar3 = strchr(_Dest,0);
    strcpy(pcVar3 + 1,param_3);
    PostMessageA(DAT_006e932c,0x46b,0,(LPARAM)_Dest);
    return 1;
  }
  else {
    if (((ushort)param_4 & 0xf) == 0) {
      FUN_00505030(param_2,param_3);
      return 1;
    }
    else {
      uVar4 = FUN_0044d8a0(param_1,param_2,param_3,param_4);
    }
  }
}
