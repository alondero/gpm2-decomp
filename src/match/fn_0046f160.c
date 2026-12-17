// MATCH: exact
// Oracle function at virtual address 0x0046f160. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_0046f160(int param_1,int param_2)

{
  struct {
    byte counter;
    byte padding[3];
    byte first;
    byte second;
    byte third;
    byte values[7];
  } f;

  if (DAT_0057b2ee != 0) {
    f.first = (byte)param_1;
    f.second = (byte)param_2;
    f.third = (&DAT_006b47aa)[((param_2 * 9) << 4) + ((param_1 * 0x1b) << 4)];
    for (f.counter = 0; f.counter < 7; f.counter++) {
      _asm xor eax, eax
      _asm mov al, byte ptr [ebp - 0x10]
      _asm mov ecx, dword ptr [ebp + 0xc]
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm lea eax, [ecx + eax*2]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm lea ecx, [ecx + ecx*2]
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm mov al, byte ptr DAT_006b479c[eax + ecx]
      _asm xor ecx, ecx
      _asm mov cl, byte ptr [ebp - 0x10]
      _asm mov byte ptr [ebp + ecx - 9], al
    }
    FUN_00506c40(0x6d,0,0xfe,0,&f.first,10);
  }
}
