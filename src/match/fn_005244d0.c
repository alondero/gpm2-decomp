// MATCH: exact
// Oracle function at virtual address 0x005244d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_0067d820;
extern unsigned short DAT_006811a2;
extern unsigned short DAT_006811a4;
extern short DAT_006811a6;
extern int DAT_0068ec62;
extern unsigned int DAT_0068ec66;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern unsigned char DAT_0068ec6e;
extern unsigned char DAT_0068ec72;
extern unsigned char DAT_0068ec74;
extern unsigned char DAT_006907c2;
extern unsigned int DAT_006dfb08;
int FUN_004051f0(int param_1, int param_2);

void FUN_005244d0(void)

{
#pragma pack(push, 1)
  struct {
    int uVar2;
    int sVar3;
    int local_2c;
    int bVar1;
    int local_24;
    int local_20;
    int local_1c;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.sVar3 = 0;
  _f.bVar1 = 0;
  _f.local_18 = 0;
  _f.local_8 = 0;
  _f.local_20 = (int)(short)(&DAT_006811a2)[DAT_0068ec66 * 7];
  _f.local_2c = (int)(short)(&DAT_006811a4)[DAT_0068ec66 * 7];
  _f.sVar3 = (&DAT_006811a6)[DAT_0068ec66 * 7];
  _f.local_c = 0;
  DAT_006dfb08 = 0xdc;
  do {
    _f.bVar1 = true;
    for (_f.local_10 = _f.local_20 + -1; _f.local_10 < _f.local_20 + 2; _f.local_10 = _f.local_10 + 1) {
      for (_f.local_14 = _f.local_2c + -1; _f.local_14 < _f.local_2c + 2; _f.local_14 = _f.local_14 + 1) {
        if ((_f.local_10 == (_f.local_20 + 0)) && (_f.local_2c == _f.local_14)) {
          continue;
        }
        if ((_f.local_10 == _f.local_1c) && (_f.local_14 == _f.local_24)) {
          continue;
        }
        _f.uVar2 = (ushort)*(byte *)(_f.local_14 * 0x280 + _f.local_10 + DAT_0067d820);
        if (((_f.uVar2 == 0x6e) || (_f.uVar2 == 0x69)) || ((_f.uVar2 >= 0x61 && (_f.uVar2 <= 0x68)))) {
          _f.bVar1 = false;
          if ((_f.uVar2 >= 0x61) && (_f.uVar2 <= 0x68)) {
            _f.sVar3 = _f.uVar2 - 0x61;
          }
          else {
            if ((_f.uVar2 == 0x69) && (_f.local_18 < 0xf)) {
              *(short *)(&DAT_006907c2 + _f.local_18 * 2) = (short)_f.local_c;
              _f.local_18 = _f.local_18 + 1;
            }
          }
          (&DAT_0068ec6a)[_f.local_c * 7] = (short)_f.local_10;
          (&DAT_0068ec6c)[_f.local_c * 7] = (short)_f.local_14;
          *(short *)(&DAT_0068ec6e + _f.local_c * 0xe) = _f.sVar3;
          *(undefined2 *)(&DAT_0068ec72 + _f.local_c * 0xe) = 0x46;
          *(undefined2 *)(&DAT_0068ec74 + _f.local_c * 0xe) = 0;
          _f.local_c = _f.local_c + 1;
          FUN_004051f0(_f.local_20,_f.local_2c);
          _f.local_1c = _f.local_20;
          _f.local_24 = _f.local_2c;
          _f.local_20 = _f.local_10;
          _f.local_2c = _f.local_14;
          _f.local_10 = _f.local_10 + 2;
          _f.local_14 = _f.local_14 + 2;
          _f.local_8 = _f.local_8 + 1;
          break;
        }
        if ((_f.uVar2 == 0x73) || (_f.uVar2 == 0x60)) {
          DAT_0068ec62 = _f.local_8;
        }
      }
    }
  } while (_f.bVar1 == 0);
}
