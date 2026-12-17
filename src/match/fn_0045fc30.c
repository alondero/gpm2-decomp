// MATCH: exact
// Oracle function at virtual address 0x0045fc30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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
extern unsigned char DAT_0066dc37;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b479a;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f4;
extern unsigned char DAT_006b47f6;
extern unsigned char DAT_006b4809;
extern unsigned char DAT_006b480d;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4);
int FUN_00459eb0(int param_1,int param_2);
int FUN_0046d070(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0046ee00(int param_1,int param_2);
int FUN_004b24d0(int param_1,int param_2);
int FUN_004c1760(int param_1,int param_2);
undefined4 FUN_0051ef20(int param_1);
int sprintf();
int strcpy();

undefined4 FUN_0045fc30(int param_1,int param_2,int param_3,int param_4)

{
  struct {
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int base;
    int loop;
    int result;
    int ret;
    char text[200];
  } f;

  f.ret = 1;
  f.base = (int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90);
  if ((DAT_0066dc37 != 0) && (FUN_0051ef20(param_3 * 3 + param_4) != 0)) {
    if (param_4 == 2) {
      LoadStringA(DAT_006f7348,0x1af8,&DAT_006e8a00,0xff);
      f.cache1 = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x3baf,&DAT_006dace0,0xff);
      f.cache2 = (int)&DAT_006dace0;
      FUN_0044d8a0(DAT_006e932c,f.cache2,f.cache1,0);
    }
    else {
      LoadStringA(DAT_006f7348,0x3bae,&DAT_006dace0,0xff);
      f.cache3 = (int)&DAT_006dace0;
      sprintf(f.text,f.cache3,param_4 + 1);
      LoadStringA(DAT_006f7348,0x1af8,&DAT_006e8a00,0xff);
      f.cache4 = (int)&DAT_006e8a00;
      FUN_0044d8a0(DAT_006e932c,f.text,f.cache4,0);
    }
    return 0;
  }
  f.result = FUN_004b24d0((int)(&DAT_006b4780 + param_3 * 0x1b0 + param_4 * 0x90),f.base);
  if (FUN_004c1760(DAT_0069c994,f.result) == 0) {
    LoadStringA(DAT_006f7348,0x1af8,&DAT_006e8a00,0xff);
    f.cache5 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x3b95,&DAT_006dace0,0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_0044d8a0(DAT_006e932c,f.cache6,f.cache5,0);
    return 0;
  }
  else {
  *(undefined2 *)(&DAT_006b47aa + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x2a);
  *(undefined2 *)(&DAT_006b4796 + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x16);
  *(undefined2 *)(&DAT_006b4798 + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x18);
  *(undefined2 *)(&DAT_006b479a + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x1a);
  *(undefined2 *)(&DAT_006b47ac + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x2c);
  for (f.loop = 0; f.loop < 7; f.loop = f.loop + 1) {
    *(undefined2 *)(&DAT_006b479c + param_4 * 0x90 + param_3 * 0x1b0 + f.loop * 2) =
         *(undefined2 *)(f.base + f.loop * 2 + 0x1c);
  }
  for (f.loop = 0; f.loop < 4; f.loop = f.loop + 1) {
    _asm mov eax, dword ptr [ebp - 0xd4]
    _asm mov ecx, dword ptr [ebp - 0xd8]
    _asm mov al, byte ptr [eax + ecx + 0x89]
    _asm mov ecx, dword ptr [ebp + 0x10]
    _asm lea ecx, [ecx + ecx*2]
    _asm lea ecx, [ecx + ecx*8]
    _asm shl ecx, 4
    _asm mov edx, dword ptr [ebp + 0x14]
    _asm lea edx, [edx + edx*8]
    _asm shl edx, 4
    _asm add ecx, edx
    _asm mov edx, dword ptr [ebp - 0xd4]
    _asm mov byte ptr DAT_006b4809[ecx + edx], al
  }
  (&DAT_006b480d)[param_4 * 0x90 + param_3 * 0x1b0] = *(byte *)(f.base + 0x8d);
  *(undefined2 *)(&DAT_006b47f2 + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x72);
  *(undefined2 *)(&DAT_006b47f6 + param_4 * 0x90 + param_3 * 0x1b0) = *(undefined2 *)(f.base + 0x76);
  *(undefined2 *)(&DAT_006b47f4 + param_4 * 0x90 + param_3 * 0x1b0) = FUN_00459eb0(param_3,param_4);
  if (param_3 == param_1) {
    strcpy((char *)((int)(&DAT_0069eb30 + param_4 * 0x42 + param_3 * 0xe78) + 0xafe),
           (char *)((int)(&DAT_0069eb30 + param_2 * 0x42 + param_3 * 0xe78) + 0xafe));
  }
  FUN_0046ee00(param_3,param_4);
  if (DAT_0057b2ee != 0) {
    FUN_0046d070(0xfe,param_3,param_4);
  }
  }
  return 1;
}
