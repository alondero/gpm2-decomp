// MATCH: exact
// Oracle function at virtual address 0x004ecb70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int DAT_005b0bd0[];
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern short DAT_00716120;
extern unsigned int DAT_00717610;
extern unsigned char DAT_0071b1a0;
extern unsigned char DAT_0071b1a4;
extern unsigned char DAT_0071b1a8;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_004111c0(int param_1,int param_2);
int FUN_00412760(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_004ecb70(void)

{
  struct frame {
    int textptr2;
    int textptr1;
    int index;
    int xwidth;
    int ypos;
    char text [52];
    int unused;
  } f;
  
  f.ypos = DAT_005b0b04;
  f.index = (uint)DAT_005b0ae0;
  f.unused = 0;
  FUN_00412760();
  while (f.ypos < 0x168) {
    _asm mov eax, dword ptr [ebp - 0x44]
    _asm cmp dword ptr DAT_0069c994, eax
    _asm jle LAB_004ecdd8
    if ((uint)*(byte *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
      f.text[0] = '\0';
    }
    else {
      sprintf(f.text,&DAT_0071b1a0,
              *(short *)(DAT_005b0bd0[f.index] + 0x8b2 + (uint)DAT_006adb1e * 0x1c) + 1);
    }
    FUN_0040d810(f.text,0x34,f.ypos + 5,10,0,0);
    FUN_0040d810(f.text,0x32,f.ypos + 3,0xdc,0,0);
    FUN_004091c0((uint)*(byte *)(DAT_005b0bd0[f.index] + 3),0x64,f.ypos,0x80,0x1e,
                 DAT_006f7344);
    f.ypos = f.ypos + 3;
    FUN_0040d810(&DAT_0069e0f0 + (uint)*(byte *)DAT_005b0bd0[f.index] * 0x14,0xf2,
                 f.ypos + 2,10,0,0);
    if ((uint)*(byte *)(DAT_005b0bd0[f.index] + 0xb) == 1) {
      FUN_0040d810(&DAT_0069e0f0 + (uint)*(byte *)DAT_005b0bd0[f.index] * 0x14,0xf0,f.ypos,
                   0xe0,0,0);
    }
    else {
      FUN_0040d810(&DAT_0069e0f0 + (uint)*(byte *)DAT_005b0bd0[f.index] * 0x14,0xf0,f.ypos,
                   0xdc,0,0);
    }
    if ((uint)*(byte *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
      f.text[0] = '\0';
    }
    else {
      sprintf(f.text,&DAT_0071b1a4,
              FUN_004111c0((uint)(&DAT_005b0ab0)[f.index],(uint)DAT_006adb1e));
    }
    FUN_0040d810(f.text,0x21e,f.ypos + 2,10,0,0);
    FUN_0040d810(f.text,0x21c,f.ypos,0xdc,0,0);
    f.ypos = f.ypos + 0x20;
    f.index = f.index + 1;
  }
LAB_004ecdd8:
  DAT_005b0b04 = DAT_005b0b04 - 4;
  if (DAT_005b0b04 < 0x28) {
    DAT_005b0b04 = DAT_005b0b04 + 0x23;
    DAT_005b0ae0++;
    if ((uint)DAT_005b0ae0 == DAT_0069c994) {
      DAT_005b0b04 = 0x168;
      DAT_005b0ae0 = 0;
    }
  }
  FUN_0049d850(0x32,0x28,0x244,0x1e);
  FUN_0049d850(0x32,0x168,0x244,0x1a);
  if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
    FUN_0044eb90(1,0x40);
  }
  else {
    FUN_0044eb90(1,0);
  }
  f.xwidth = 0x16;
  LoadStringA(DAT_006f7348,0x22fd,&DAT_006dace0,0xff);
  f.textptr1 = (int)&DAT_006dace0;
  FUN_0040d810(f.textptr1,f.xwidth,0x1b,10,0,0);
  LoadStringA(DAT_006f7348,0x22fd,&DAT_006dace0,0xff);
  f.textptr2 = (int)&DAT_006dace0;
  f.xwidth = FUN_0040d810(f.textptr2,f.xwidth - 3,0x18,0xdc,0,0);
  sprintf(f.text,&DAT_0071b1a8,(int)DAT_00716120);
  FUN_0040d810(f.text,f.xwidth + 9,0x1b,10,0,0);
  FUN_0040d810(f.text,f.xwidth + 6,0x18,0xe0,0,0);
  FUN_0044d6a0(0x13,0x14,0x24e,0x1e);
  FUN_0044d6a0(0x32,0x3c,0x24e,300);
}
