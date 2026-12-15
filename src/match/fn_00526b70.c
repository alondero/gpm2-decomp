// MATCH: exact
// Oracle function at virtual address 0x00526b70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern char DAT_00645fe6;
extern short DAT_00646048;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern int DAT_006be744;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
extern char DAT_0071c4f0;
int FUN_00406de0();
undefined * FUN_004087b0(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00526b70(int param_1,int param_2)

{
  struct {
    int columnbase;
    int carid;
    int shade;
    int y;
    char text[8];
    int x;
  } frame;
  
  frame.carid = (int)*(short *)(&DAT_00645fe6 + param_1 * 2);
  if (param_1 >= 0xd) {
    frame.x = 0xf0;
  }
  else {
    frame.x = 0x23;
  }
  if (param_1 >= 0xd) {
    frame.columnbase = (param_1 + -0xd) * 0x10;
  }
  else {
    frame.columnbase = param_1 << 4;
  }
  frame.y = frame.columnbase + 0x24;
  sprintf(frame.text,&DAT_0071c4f0,FUN_00527180(frame.carid));
  if (DAT_00646048 == param_1) {
    DAT_006dd4f8 = 'd';
    frame.shade = (int)(char)DAT_006dd4f8;
  }
  else {
    DAT_006dd4f8 = '\v';
    frame.shade = 0xdc;
  }
  FUN_00406de0(frame.text,frame.x,frame.y,0,DAT_006dd4f8);
  FUN_00406de0(FUN_004087b0((int)*(short *)(frame.carid * 0x606 + 0x22 + DAT_00638ba8)),
               frame.x + 0x19,frame.y,0,frame.shade);
  FUN_00406de0(&DAT_0069e0f0 +
               (uint)(byte)(&DAT_0069eb30)[*(short *)(frame.carid * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
               * 0x14,frame.x + 0x8c,frame.y,0,(int)DAT_006dd4f8);
  if (param_2 != 0) {
    _asm push 0x10
    _asm push 0xc8
    _asm mov eax, dword ptr [DAT_006be744]
    _asm add eax, dword ptr [ebp - 0x10]
    _asm push eax
    _asm mov eax, dword ptr [ebp - 4]
    _asm add eax, dword ptr [DAT_006e8eec]
    _asm push eax
    _asm call FUN_0044d6a0
    _asm add esp, 0x10
  }
}
