// MATCH: exact
// Oracle function at virtual address 0x004f93c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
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

extern unsigned char DAT_0058aa20;
extern unsigned int DAT_0058aa38;
extern unsigned int DAT_0058aa44;
extern unsigned int DAT_0058aa48;
extern char s_X_Y____d__d_0071b558[];
int sprintf();
int strlen();

void FUN_004f93c0(HDC param_1)

{
  struct {
    TEXTMETRICA metrics;
    RECT client;
    RECT window;
    char text[200];
  } frame;
  
  _asm test byte ptr DAT_0058aa20, 0x20
  _asm je paint_done
  {
    GetClientRect(DAT_0058aa38,&frame.client);
    GetWindowRect(DAT_0058aa38,&frame.window);
    GetTextMetricsA(param_1,&frame.metrics);
    sprintf(frame.text,s_X_Y____d__d_0071b558,DAT_0058aa44 - frame.window.left,DAT_0058aa48 - frame.window.top);
    SetBkColor(param_1,0xaaaaaa);
    frame.client.top = frame.client.bottom - (frame.metrics.tmHeight + 1);
    ExtTextOutA(param_1,2,frame.client.top,2,&frame.client,frame.text,strlen(frame.text),0);
  }
paint_done:
  ;
}
