// MATCH: exact
// Oracle function at virtual address 0x0044cea0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ea;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f04;
extern unsigned char DAT_00589f21;
extern unsigned int DAT_0069c8c0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s__s__s__s_00717518[];
int sprintf();

void FUN_0044cea0(void)

{
  struct {
    char *format;
    HWND dialog;
    int loop;
    int result;
    char text[200];
  } frame;
  
  frame.dialog = DAT_0069c8c0;
  SendMessageA(GetDlgItem(frame.dialog,0x3f4),0x184,0,0);
  frame.loop = 1;
  goto network_time_test;
network_time_increment:
  frame.loop = frame.loop + 1;
network_time_test:
  _asm mov eax, dword ptr [ebp - 0xd0]
  _asm cmp dword ptr [DAT_0057b2ea], eax
  _asm jle network_time_done
  LoadStringA(DAT_006f7348,0x3e95,&DAT_006dace0,0xff);
  frame.format = &DAT_006dace0;
  sprintf(frame.text,s__s__s__s_00717518,&DAT_00589f00 + frame.loop * 0x22 + 4,frame.format,
          &DAT_0069e0f0 +
          (uint)(byte)(&DAT_0069eb30)[(uint)(byte)(&DAT_00589f21)[frame.loop * 0x22] * 0xe78] * 0x14
         );
  frame.result = SendDlgItemMessageA(frame.dialog,0x3f4,0x180,0,(LPARAM)frame.text);
  goto network_time_increment;
network_time_done:
  ;
}
