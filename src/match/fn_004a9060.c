// MATCH: exact
// Oracle function at virtual address 0x004a9060. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern int DAT_00638ba8;
extern char DAT_0067db30;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1cb2;
extern short DAT_006b1fac;
undefined4 * FUN_004aad90(undefined4 *param_1);
undefined4 FUN_004c32f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
int FUN_0051ef20(int car);

void FUN_004a9060(void)

{
#pragma pack(push, 1)
  struct {
    undefined1 local_48 [28];
    int local_2c;
    undefined4 local_28 [2];
    short local_20;
    short local_1e;
    short local_1c;
    unsigned char _pad1[14];
    undefined4 local_c;
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_2c = 0;
  _f.local_c = 0;
  if (DAT_006b1fac != 0) {
    *(_copy_26 *)(_f.local_28) = *(_copy_26 *)((undefined4 *)FUN_004aad90(_f.local_48));
  }
  for (_f.local_2c = 0; _f.local_2c < 0x1a; _f.local_2c = _f.local_2c + 1) {
    for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
      *(undefined4 *)(&DAT_0067db30 + _f.local_8 * 4) = 0;
    }
  }
  for (_f.local_2c = 0; _f.local_2c < 0x1a; _f.local_2c = _f.local_2c + 1) {
    for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
      if (((*(short *)(_f.local_8 * 0x606 + 0x502 + DAT_00638ba8) == _f.local_2c) &&
          (*(int *)(&DAT_0067db30 + _f.local_8 * 4) == 0)) &&
         (*(byte *)(_f.local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
        *(undefined4 *)(&DAT_0067db30 + _f.local_8 * 4) = 1;
        break;
      }
    }
    if (_f.local_8 >= 39) {
      for (_f.local_8 = 0; _f.local_8 < 0x27; _f.local_8 = _f.local_8 + 1) {
        if (((*(int *)(&DAT_0067db30 + _f.local_8 * 4) == 0) &&
            FUN_0051ef20(_f.local_8) != 0) &&
           (*(byte *)(_f.local_8 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
          *(undefined4 *)(&DAT_0067db30 + _f.local_8 * 4) = 1;
          break;
        }
      }
    }
    if (_f.local_8 < 0x27) {
      if (*(short *)(_f.local_8 * 0x606 + 0x4fc + DAT_00638ba8) != 9999) {
        if (FUN_004c32f0(0,(int)*(short *)(&DAT_006b1ca8 + _f.local_2c * 0x1a),
                         (int)*(short *)(&DAT_006b1caa + _f.local_2c * 0x1a),
                         (int)(short)(&DAT_006b1cac)[_f.local_2c * 0xd],0,(int)_f.local_20,
                         (int)_f.local_1e,(int)_f.local_1c) != 0) {
          (&DAT_006b1cb2)[_f.local_2c * 0xd] = 2;
        }
        else {
          (&DAT_006b1cb2)[_f.local_2c * 0xd] = 1;
        }
      }
      else {
        (&DAT_006b1cb2)[_f.local_2c * 0xd] = 0;
      }
    }
  }
}
