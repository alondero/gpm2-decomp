// MATCH: exact
// Oracle function at virtual address 0x004eb740. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

extern unsigned char DAT_005b0ae0;
extern unsigned int DAT_005b0b04;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b3940;
extern unsigned int DAT_006f7344;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_004eb740(void)

{
  struct frame {
    undefined *row;
    int ypos;
    int xpos;
    int counter;
    int scroll;
  } f;
  
  f.scroll = DAT_005b0b04;
  f.counter = 0;
  f.ypos = 0x32;
  for (; f.counter < 10; f.counter = f.counter + 1) {
    if (f.scroll < 0x32) {
      f.xpos = 0x32;
    }
    else {
      f.xpos = f.scroll;
    }
    if ((0x32 < f.xpos) && (f.xpos < 0x1fe)) {
      FUN_0049d850(f.xpos,f.ypos,0x27e - f.xpos,0x1e);
      FUN_004091c0(f.counter,f.xpos,f.ypos,0x80,0x1e,DAT_006f7344);
      if (f.xpos + 0x82 < 0x1fe) {
        if (0 <= (int)((uint)DAT_005b0ae0 + f.counter)) {
          f.row = &DAT_006b1620 + ((uint)DAT_005b0ae0 + f.counter) * 0x15;
        }
        else {
          _asm xor eax, eax
          _asm mov al, byte ptr DAT_005b0ae0
          _asm add eax, dword ptr [ebp - 8]
          _asm neg eax
          _asm lea eax, [eax*4 - 4]
          _asm lea eax, [eax + eax*4]
          _asm add eax, offset DAT_006b3940
          _asm mov dword ptr [ebp - 0x14], eax
        }
        FUN_0040d810(f.row,f.xpos + 0x82,f.ypos,10,0x1fe,0);
      }
    }
    f.scroll = f.scroll + 0x32;
    f.ypos = f.ypos + 0x23;
  }
  DAT_005b0b04 = DAT_005b0b04 + -10;
  FUN_0044d6a0(0x32,0x32,0x1d6,400);
}
