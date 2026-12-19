// MATCH: exact
// Oracle function at virtual address 0x004f78a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#include <windows.h>
#undef WinGGetDIBPointer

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

extern unsigned char DAT_0058abc0;
extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_0058abd0;
extern unsigned char DAT_0058abd4;
extern unsigned char DAT_0058abf8;
extern unsigned char DAT_00590102;
extern unsigned char DAT_00590106;
extern unsigned char DAT_0059010a;
extern unsigned char DAT_0059010e;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_00717604;
extern unsigned char DAT_0071b320;
extern unsigned int DAT_0071b33c;
extern char s_GPM_2_0071b318[];
int FUN_004013c0(void);
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
HDC FUN_0044dfc0(void);
int FUN_0044e120(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4);
undefined4 FUN_004f4bd0(int param_1,undefined4 param_2,int *param_3,byte param_4,LPCSTR param_5, undefined4 param_6);
int FUN_004f50e0(int param_1);
int FUN_004f5250(int param_1);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_004f81f0(int param_1);
int FUN_004f8570(void);
int FUN_004f8620(void);
int __stdcall WinGGetDIBPointer(int, int);

undefined4
FUN_004f78a0(int param_1,undefined4 param_2,char *param_3,uint param_4,undefined4 param_5,
            undefined4 param_6,undefined4 param_7)

{
#pragma pack(push, 1)
  struct {
    int local_448;
    int local_444;
    undefined1 local_440 [1064];
    int local_18;
    HDC local_14;
    int local_10;
    HGDIOBJ local_c;
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_444 = 0;
  _f.local_10 = 1;
  _f.local_8 = DAT_0071b33c;
  for (; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
    if (*(int *)(&DAT_0058abc8 + _f.local_444 * 0x555a) == 0) {
      DAT_0071b33c = _f.local_444;
      _f.local_10 = 0;
      break;
    }
  }
  if (_f.local_10 != 0) {
    return 0;
  }
  _f.local_18 = DAT_0071b33c;
  for (_f.local_444 = 0; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
    if ((*(int *)(&DAT_0058abc8 + _f.local_444 * 0x555a) != 0) &&
       (*(int *)(&DAT_0058abc0 + _f.local_444 * 0x555a) == param_1)) {
      DAT_0071b33c = _f.local_444;
      FUN_004f50e0(_f.local_444);
      return 0;
    }
  }
  if (DAT_0071b33c == 0) {
    return 0;
  }
  _f.local_14 = (HDC)FUN_0044dfc0();
  _f.local_c = SelectObject(_f.local_14,DAT_00717604);
  SelectObject(_f.local_14,_f.local_c);
  FUN_00408740(_f.local_14,DAT_00713cf4,0);
  DAT_00713d40 = 0;
  DAT_006f7380 = _f.local_14;
  DAT_006dd4f4 = WinGGetDIBPointer(_f.local_c,_f.local_440);
  if ((param_4 & 4) != 0) {
    FUN_0044e120(param_5,param_6,param_7,0);
  }
  FUN_004f7d80(DAT_0071b33c,0);
  if (param_3 == (char *)0x0) {
    param_3 = s_GPM_2_0071b318;
  }
  if ((param_4 & 4) != 0) {
    _f.local_448 = FUN_004f4bd0(DAT_0071b33c,param_1,param_2,param_4,param_3,(void *)FUN_004f8570,
                             (void *)FUN_004f8620);
  }
  else if ((param_4 & 2) != 0) {
    _f.local_448 = FUN_004f4bd0(DAT_0071b33c,param_1,param_2,param_4,param_3,param_5,param_6);
  }
  *(int *)(&DAT_0058abc0 + DAT_0071b33c * 0x555a) = param_1;
  *(HDC *)((int)&DAT_00590106 + DAT_0071b33c * 0x555a) = _f.local_14;
  *(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) = _f.local_448;
  *(undefined4 *)((int)&DAT_00590102 + DAT_0071b33c * 0x555a) = DAT_006dd4f4;
  *(uint *)(&DAT_0058abd4 + DAT_0071b33c * 0x555a) = param_4;
  *(int *)(&DAT_0058abd0 + DAT_0071b33c * 0x555a) = _f.local_8;
  if ((param_4 & 4) != 0) {
    *(undefined4 *)(&DAT_0058abf8 + DAT_0071b33c * 0x555a) = 1;
  }
  else {
    *(undefined4 *)(&DAT_0058abf8 + DAT_0071b33c * 0x555a) = 0;
  }
  *(HGLOBAL *)(&DAT_0059010e + DAT_0071b33c * 0x555a) = GlobalAlloc(0,0x47b80);
  *(LPVOID *)(&DAT_0059010a + DAT_0071b33c * 0x555a) =
       GlobalLock(*(HGLOBAL *)(&DAT_0059010e + DAT_0071b33c * 0x555a));
  FUN_004013c0();
  if ((_f.local_448 != 0) && (*(int *)((int)&DAT_00590106 + DAT_0071b33c * 0x555a) != 0) &&
     (*(int *)((int)&DAT_00590102 + DAT_0071b33c * 0x555a) != 0) &&
     (*(int *)(&DAT_0059010a + DAT_0071b33c * 0x555a) != 0)) {
    FUN_004f81f0(DAT_0071b33c);
    if ((param_4 & 0x100) != 0) {
      DAT_0071b320 = 0;
    }
    else {
      DAT_0071b320 = 1;
    }
  }
  else {
    FUN_004f5250(DAT_0071b33c);
    DAT_0071b33c = 0;
  }
  return 1;
}
