// MATCH: exact
// Oracle function at virtual address 0x004ed5e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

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
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (short)(b))
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffffff))
#define CONCAT21(a, b) (((unsigned int)(unsigned short)(a) << 8) | (unsigned char)(b))
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (unsigned short)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define ZEXT14(x) ((unsigned int)(unsigned char)(x))
#define ZEXT24(x) ((unsigned int)(unsigned short)(x))
#define ZEXT12(x) ((short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_005b03e0;
extern unsigned char DAT_005b04a8;
extern unsigned char DAT_005b04d0;
extern unsigned char DAT_005b04d1;
extern char DAT_005b04d2;
extern unsigned char DAT_005b04d3;
extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
int FUN_0044dae0(int param_1,int param_2);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void FUN_004ed5e0(short *param_1)

{
#pragma pack(push, 1)
  struct {
    short * sp;
    int i;
    short count;
    unsigned char _pad1[2];
    byte * p;
    int dummy;
    int acc;
    int run;
  } _f;
#pragma pack(pop)

  _f.acc = 0;
  _f.p = (byte *)param_1;
  _f.sp = (short *)_f.p;
  _f.dummy = 0;
  _f.count = *_f.sp;
  _f.p = _f.p + 2;
  while (--_f.count >= 0) {
    _f.acc += *_f.p;
    _f.p = _f.p + 1;
    _f.run = (uint)*_f.p;
    _f.p = _f.p + 1;
    if (_f.run == 0) {
      _f.run = 0x100;
    }
    for (_f.i = 0; 0 + _f.i < _f.run; _f.i = _f.i + 1) {
      (&DAT_005b04d2)[_f.acc * 4] = *_f.p << DAT_005b04a8;
      _f.p = _f.p + 1;
      (&DAT_005b04d1)[_f.acc * 4] = *_f.p << DAT_005b04a8;
      _f.p = _f.p + 1;
      (&DAT_005b04d0)[_f.acc * 4] = *_f.p << DAT_005b04a8;
      _f.p = _f.p + 1;
      (&DAT_005b04d3)[_f.acc * 4] = 0;
      _f.acc = _f.acc + 1;
    }
  }
  if (DAT_00713cf4 != (HGDIOBJ)0x0) {
    DeleteObject(DAT_00713cf4);
  }
  DAT_00713cf4 = (HGDIOBJ)FUN_0044dae0((int)&DAT_005b04d0,0x100);
  FUN_00408740((HDC)DAT_005b03e0,(HPALETTE)DAT_00713cf4,0);
  FUN_00408740((HDC)DAT_006dacd0,(HPALETTE)DAT_00713cf4,0);
  WinGSetDIBColorTable(DAT_005b03e0,0,0x100,(int)&DAT_005b04d0);
  WinGSetDIBColorTable(DAT_006f7380,0,0x100,(int)&DAT_005b04d0);
}
