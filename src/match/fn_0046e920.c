// MATCH: exact
// Oracle function at virtual address 0x0046e920. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_00406e20(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
undefined4 FUN_0045bae0(int param_1,int param_2,int param_3,int param_4,int param_5);
undefined4 FUN_0045c000(int param_1,int param_2);
int FUN_0046daa0(int param_1,int param_2);
undefined4 FUN_0046db80(int param_1,int param_2,uint param_3);
undefined4 FUN_0046e8c0(undefined4 param_1,undefined4 param_2,int param_3);
int FUN_0046ec20(void);
undefined * FUN_004a6370(undefined4 param_1);
byte * FUN_004c9950(int param_1,int param_2);
int sprintf();

void FUN_0046e920(int param_1,undefined4 param_2,int param_3,int param_4)

{
  struct frame {
    char *caption;
    char *format;
    int index;
    int cost;
    int count;
    int part;
    char text[200];
  } f;
  
  f.cost = 0;
  f.count = 0;
  for (f.index = param_3; f.index < param_4; f.index = f.index + 1) {
    if (FUN_0046e8c0(param_1,param_2,f.index) != 0) {
      f.part = FUN_004c9950(param_1,f.index);
      _asm mov eax, dword ptr [ebp + 8]
      _asm mov ecx, eax
      _asm lea eax, [eax + eax*8]
      _asm lea eax, [ecx + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm lea eax, [eax + eax*4]
      _asm add eax, ecx
      _asm mov ecx, dword ptr [ebp - 0xd8]
      _asm shl ecx, 4
      _asm lea eax, [ecx + eax*4]
      _asm mov ecx, dword ptr [ebp - 0xcc]
      _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
      _asm and eax, 0xff
      _asm mov ecx, dword ptr [ebp - 0xd8]
      _asm shl ecx, 4
      _asm add eax, ecx
      _asm lea eax, [eax + eax*2]
      _asm mov eax, dword ptr DAT_006b2250[eax*2]
      _asm add dword ptr [ebp - 0xd4], eax
      _asm add dword ptr [ebp - 0xd0], 0xa
    }
  }
  if (FUN_0046db80(param_1,f.count,f.cost) != 0) {
    LoadStringA(DAT_006f7348,0x2719,&DAT_006dace0,0xff);
    f.format = &DAT_006dace0;
    sprintf(f.text,f.format,FUN_004a6370(f.cost));
    LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
    f.caption = &DAT_006e8a00;
    if (FUN_0044d760(DAT_006e932c,f.text,f.caption,1) == 1) {
      for (f.index = param_3; f.index < param_4; f.index = f.index + 1) {
        if (FUN_0046e8c0(param_1,param_2,f.index) != 0) {
          f.part = FUN_004c9950(param_1,f.index);
          if (FUN_0045bae0(param_1,param_2,f.index,
                           (uint)(byte)(&DAT_0069f16c)[((param_1 * 0xe78 + f.part) | 0) + f.index * 0x10],0) == 0) {
            if (FUN_0045c000(param_1,(uint)(byte)(&DAT_0069f16c)[((param_1 * 0xe78 + f.part) | 0) + f.index * 0x10]) != 0) {
              _asm push 0
              _asm mov eax, dword ptr [ebp - 0xd8]
              _asm movsx eax, byte ptr DAT_0069ced4[eax]
              _asm mov ecx, dword ptr [ebp + 8]
              _asm mov edx, ecx
              _asm lea ecx, [ecx + ecx*8]
              _asm lea ecx, [edx + ecx*4]
              _asm lea ecx, [ecx + ecx*4]
              _asm lea ecx, [ecx + ecx*4]
              _asm add ecx, edx
              _asm lea eax, [eax + ecx*4]
              _asm mov ecx, dword ptr [ebp - 0xd8]
              _asm shl ecx, 4
              _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
              _asm and eax, 0xff
              _asm push eax
              _asm mov eax, dword ptr [ebp - 0xd8]
              _asm push eax
              _asm mov eax, dword ptr [ebp + 0xc]
              _asm push eax
              _asm mov eax, dword ptr [ebp + 8]
              _asm push eax
              _asm call FUN_0045bae0
              _asm add esp, 0x14
            }
          }
        }
      }
      FUN_0046daa0(param_1,param_2);
      FUN_00406e20(4);
      FUN_0046ec20();
    }
  }
}
