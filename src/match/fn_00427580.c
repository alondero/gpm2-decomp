// MATCH: exact
// Oracle function at virtual address 0x00427580. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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
typedef struct { unsigned char b[174]; } _copy_174;
#pragma pack(pop)
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
int FUN_00427ab0(void);
undefined4 FUN_0042af30(uint param_1);
int FUN_0042b030(uint param_1,int *param_2,int *param_3);
int rand();

int FUN_00427580(int param_1,int param_2)

{
#pragma pack(push, 1)
  struct {
    int local_c4;
    int local_c0;
    undefined4 local_bc [44];
    int local_c;
    int local_8;
  } _f;
#pragma pack(pop)
  
  if ((param_2 < 0) || (param_2 >= 78)) {
    param_2 = FUN_00427ab0();
  }
  if ((param_1 < 0) || (param_1 >= 78)) {
    do {
      param_1 = (rand() * 0x30) / 0x7fff + 0x1e;
    } while ((&DAT_006adb21)[param_1 * 0xae] != '\x0e');
  }
  *(_copy_174 *)(_f.local_bc) = *(_copy_174 *)((undefined4 *)(&DAT_006adb20 + param_2 * 0xae));
  *(_copy_174 *)((undefined4 *)(&DAT_006adb20 + param_2 * 0xae)) = *(_copy_174 *)((undefined4 *)(&DAT_006adb20 + param_1 * 0xae));
  *(_copy_174 *)((undefined4 *)(&DAT_006adb20 + param_1 * 0xae)) = *(_copy_174 *)(_f.local_bc);
  FUN_0042b030(param_2,&_f.local_c4,&_f.local_c0);
  FUN_0042b030(param_1,&_f.local_c,&_f.local_8);
  if (FUN_0042af30(param_2) != 0) {
    (&DAT_0069eee4)[(_f.local_c0 + 4) * 0x34 + _f.local_c4 * 0xe78] = (undefined1)param_1;
  }
  if (FUN_0042af30(param_1) != 0) {
    (&DAT_0069eee4)[(_f.local_8 + 4) * 0x34 + _f.local_c * 0xe78] = (undefined1)param_2;
  }
  return param_2;
}
