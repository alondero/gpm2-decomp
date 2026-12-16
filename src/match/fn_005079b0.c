// MATCH: exact
// Oracle function at virtual address 0x005079b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0055dbec;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071b9a8;
extern unsigned int _DAT_0055dbe4;
extern unsigned int _DAT_0055dbe8;
extern unsigned int _DAT_0055dbf0;
extern unsigned int _DAT_0055dbf4;
extern unsigned int _DAT_0055dbf8;
extern unsigned int _DAT_0055dbfc;
int sprintf();
int strlen();


void __fastcall FUN_005079b0(int param_1)

{
  struct frame {
    int string_ptr;
    RECT local_128;
    TEXTMETRICA local_118;
    HDC local_e0;
    char local_dc [200];
    RECT local_14;
  } f;
  
  f.local_e0 = GetDC(DAT_0071b9a8);
  GetClientRect(DAT_0071b9a8,&f.local_128);
  GetTextMetricsA(f.local_e0,&f.local_118);
  f.local_14.left = f.local_128.left + 0xf;
  f.local_14.right = (f.local_128.right - f.local_128.left) - f.local_14.left * 2;
  f.local_14.top = f.local_118.tmHeight * 3 + 5;
  _asm mov eax, dword ptr [ebp - 0x114]
  _asm cdq
  _asm sub eax, edx
  _asm sar eax, 1
  _asm mov ecx, dword ptr [ebp - 0xc]
  _asm add ecx, eax
  _asm add ecx, dword ptr [ebp - 0x114]
  _asm mov dword ptr [ebp - 4], ecx
  if (*(int *)(param_1 + 0xc) != DAT_0055dbec) {
    FillRect(f.local_e0,&f.local_14,GetStockObject(4));
    if ((*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10)) && (0 < *(int *)(param_1 + 0x10)) &&
        (0 < *(int *)(param_1 + 0xc))) {
      f.local_14.right = (*(int *)(param_1 + 0xc) * f.local_14.right) / *(int *)(param_1 + 0x10);
      _asm mov eax, dword ptr [ebp - 0x10]
      _asm cmp dword ptr [ebp - 8], eax
      _asm jl fill_done
      FillRect(f.local_e0,&f.local_14,GetStockObject(2));
fill_done:
      ;
    }
    LoadStringA(DAT_006f7348,0x3e83,&DAT_006dace0,0xff);
  f.string_ptr = (int)&DAT_006dace0;
    sprintf(f.local_dc,f.string_ptr,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));
    TextOutA(f.local_e0,f.local_14.left,(f.local_14.top - f.local_118.tmHeight) + -0x14,f.local_dc,strlen(f.local_dc));
  }
  ReleaseDC(DAT_0071b9a8,f.local_e0);
  _DAT_0055dbe4 = *(undefined4 *)(param_1 + 0x30);
  _DAT_0055dbe8 = *(undefined4 *)(param_1 + 0x40);
  DAT_0055dbec = *(undefined4 *)(param_1 + 0xc);
  _DAT_0055dbf0 = *(undefined4 *)(param_1 + 0x38);
  _DAT_0055dbf4 = *(undefined4 *)(param_1 + 0x4c);
  _DAT_0055dbf8 = *(undefined4 *)(param_1 + 0x10);
  _DAT_0055dbfc = (int)*(char *)(param_1 + 0x5a);
}
