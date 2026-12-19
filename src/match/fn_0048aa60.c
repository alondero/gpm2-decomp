// MATCH: exact
// Oracle function at virtual address 0x0048aa60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645ddc;
extern short DAT_00647458;
extern short *DAT_0066d1b0;
extern unsigned int DAT_006b75f0;
extern unsigned int DAT_006dd4f4;
int FUN_0044d670(int a1, int a2, int a3, int a4);

#define CELL_OK(v) ((((v) >= 0x60) && ((v) <= 0x6d)) || (((v) == 0x70) || (((v) == 0x71) || (((v) == 0x72) || ((v) == 0x73)))))

void FUN_0048aa60(uint param_1,uint param_2)

{
#pragma pack(push, 1)
  struct {
    int flag9;
    int flag8;
    int flag7;
    int flag6;
    int flag5;
    int flag4;
    int flag3;
    int flag2;
    int flag1;
    int iVar2;
  } _f;
#pragma pack(pop)
  
  if (!((((param_1 < 400) && (2 < param_1)) && (2 < param_2)) && (param_2 < 400))) {
  }
  else {
    _f.iVar2 = param_2 * 0x280 + param_1;
    DAT_00645ddc = (ushort)*(byte *)(_f.iVar2 + DAT_006b75f0);
    if (CELL_OK(DAT_00645ddc)) {
      _f.flag1 = true;
    }
    else {
      _f.flag1 = false;
    }
    if (_f.flag1) {
      *(undefined1 *)(_f.iVar2 + DAT_006b75f0) = 0x10;
      *(undefined1 *)(_f.iVar2 + DAT_006dd4f4) = 0xff;
      FUN_0044d670(param_1,param_2,param_1 + 2,param_2 + 2);
      *DAT_0066d1b0 = (ushort)param_1;
      DAT_0066d1b0 = DAT_0066d1b0 + 1;
      *DAT_0066d1b0 = (ushort)param_2;
      DAT_0066d1b0 = DAT_0066d1b0 + 1;
      DAT_00647458++;
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + -1 + DAT_006b75f0))) {
      _f.flag2 = true;
    }
    else {
      _f.flag2 = false;
    }
    if (_f.flag2) {
      FUN_0048aa60(param_1 - 1,param_2);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + 1 + DAT_006b75f0))) {
      _f.flag3 = true;
    }
    else {
      _f.flag3 = false;
    }
    if (_f.flag3) {
      FUN_0048aa60(param_1 + 1,param_2);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + -0x280 + DAT_006b75f0))) {
      _f.flag4 = true;
    }
    else {
      _f.flag4 = false;
    }
    if (_f.flag4) {
      FUN_0048aa60(param_1,param_2 - 1);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + 0x280 + DAT_006b75f0))) {
      _f.flag5 = true;
    }
    else {
      _f.flag5 = false;
    }
    if (_f.flag5) {
      FUN_0048aa60(param_1,param_2 + 1);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + -0x281 + DAT_006b75f0))) {
      _f.flag6 = true;
    }
    else {
      _f.flag6 = false;
    }
    if (_f.flag6) {
      FUN_0048aa60(param_1 - 1,param_2 - 1);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + 0x281 + DAT_006b75f0))) {
      _f.flag7 = true;
    }
    else {
      _f.flag7 = false;
    }
    if (_f.flag7) {
      FUN_0048aa60(param_1 + 1,param_2 + 1);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + -0x27f + DAT_006b75f0))) {
      _f.flag8 = true;
    }
    else {
      _f.flag8 = false;
    }
    if (_f.flag8) {
      FUN_0048aa60(param_1 + 1,param_2 - 1);
    }
    if (CELL_OK(*(byte *)(_f.iVar2 + 0x27f + DAT_006b75f0))) {
      _f.flag9 = true;
    }
    else {
      _f.flag9 = false;
    }
    if (_f.flag9) {
      FUN_0048aa60(param_1 - 1,param_2 + 1);
    }
  }
}
