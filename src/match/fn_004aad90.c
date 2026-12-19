// MATCH: exact
// Oracle function at virtual address 0x004aad90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern short DAT_006b1ca8;
extern short DAT_006b1caa;
extern short DAT_006b1cac;

undefined4 * FUN_004aad90(undefined4 *param_1)

{
#pragma pack(push, 1)
  struct {
    undefined4 local_24 [2];
    short local_1c;
    short local_1a;
    undefined2 local_18;
    unsigned char _pad1[14];
    uint local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_8 = (uint)((int)DAT_006b1cac + (DAT_006b1ca8 * 0x3c + (int)DAT_006b1caa) * 1000);
  _f.local_8 = _f.local_8 * 0x6b;
  _f.local_8 = _f.local_8 / 100;
  _f.local_1c = (short)((unsigned int)_f.local_8 / 60000);
  _f.local_1a = (short)((unsigned int)_f.local_8 / 1000 - _f.local_1c * 0x3c);
  _f.local_18 = (short)((unsigned int)_f.local_8 % 1000);
  *(_copy_26 *)(param_1) = *(_copy_26 *)(_f.local_24);
  return param_1;
}
