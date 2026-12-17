// MATCH: exact
// Oracle function at virtual address 0x004ea8e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b3940;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_0071b108;
extern unsigned char DAT_0071b10c;
extern unsigned char DAT_0071b110;
extern unsigned char DAT_0071b114;
extern unsigned char DAT_0071b118;
extern unsigned char DAT_0071b11c;
int FUN_004039a0(int param_1,int param_2,int param_3,int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411240(int param_1);
int FUN_00411290(int param_1);
int FUN_0044fe20(int param_1,int param_2);
int sprintf();

void FUN_004ea8e0(void)

{
  struct {
    int pointer;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int bytevalue;
    int y;
    int index;
    int rows;
    char text[152];
  } f;

  f.index = DAT_0069c994;
  f.y = 0x6a;
  f.rows = 0;
  FUN_0040bd30(0x3c);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1bc3,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache1,0x43,0x59,0);
  LoadStringA(DAT_006f7348,0x102f,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache2,0x6b,0x59,0);
  LoadStringA(DAT_006f7348,0x1bc4,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,0xf0,0x59,0);
  LoadStringA(DAT_006f7348,0x102e,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache4,0x106,0x59,0);
  LoadStringA(DAT_006f7348,0x1bc5,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache5,0x1ab,0x59,0);
  LoadStringA(DAT_006f7348,0x1bc4,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x22f,0x59,0);
  while ((int)(uint)DAT_006adb1e > f.index && f.rows < 0x10) {
    f.bytevalue = (uint)(byte)(&DAT_00716132)[f.index];
    if ((uint)(byte)(&DAT_0069eb3b)[f.bytevalue * 0xe78] == 1) {
      DAT_006dd4f8 = 0xdc;
    }
    else {
      DAT_006dd4f8 = 0xb;
    }
    sprintf(f.text,&DAT_0071b108,f.index + 0x7cc);
    FUN_004039a0((int)f.text,0x43,f.y,0);
    sprintf(f.text,&DAT_0071b10c,(int)(&DAT_0069e0f0 + f.bytevalue * 0x14));
    FUN_004039a0((int)f.text,0x6b,f.y,0);
    sprintf(f.text,&DAT_0071b110,FUN_00411240(f.index));
    FUN_004039a0((int)f.text,0xee,f.y,0);
    f.bytevalue = (uint)(byte)(&DAT_007161d2)[f.index];
    if ((uint)(byte)(&DAT_0069eb3b)[f.bytevalue * 0xe78] == 1) {
      DAT_006dd4f8 = 0xdc;
    }
    else {
      DAT_006dd4f8 = 0xb;
    }
    if ((char)(&DAT_007161aa)[f.index] >= 0) {
      f.pointer = (int)(&DAT_006b1620 + (char)(&DAT_007161aa)[f.index] * 0x15);
    }
    else {
      _asm mov eax, dword ptr [ebp - 0xa0]
      _asm movsx eax, byte ptr DAT_007161aa[eax]
      _asm neg eax
      _asm lea eax, [eax*4 - 4]
      _asm lea eax, [eax + eax*4]
      _asm add eax, offset DAT_006b3940
      _asm mov dword ptr [ebp - 0xc4], eax
    }
    sprintf(f.text,&DAT_0071b114,f.pointer);
    FUN_004039a0((int)f.text,0x106,f.y,0);
    sprintf(f.text,&DAT_0071b118,(int)(&DAT_0069e0f0 + f.bytevalue * 0x14));
    FUN_004039a0((int)f.text,0x1ab,f.y,0);
    sprintf(f.text,&DAT_0071b11c,FUN_00411290(f.index));
    FUN_004039a0((int)f.text,0x22d,f.y,0);
    f.y = f.y + 0x10;
    f.index = f.index + 1;
    f.rows = f.rows + 1;
  }
  if ((int)(uint)DAT_006adb1e >= 0x10 && (int)(uint)DAT_006adb1e - 1 <= f.index) {
    FUN_0044fe20(2,0);
  }
}
