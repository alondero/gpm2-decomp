// MATCH: exact
// Oracle function at virtual address 0x004ded40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern unsigned char DAT_00692f9c;
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_00450ad0(void);
int FUN_004a3d80(void);
int FUN_004d71a0();

void FUN_004ded40(void)

{
  int local_8;
  
  switch (DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    FUN_004d71a0();
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (local_8 >= 100) {
      FUN_00450ad0();
    }
    else {
      if (DAT_006e8ef0 == '\n') {
        DAT_0069c998 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        DAT_0069c998 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      DAT_0069c994 = 2;
      *(_copy_148 *)(&DAT_006ac440) = *(_copy_148 *)((undefined4 *)(&DAT_006b65f0 + DAT_0069c998 * 0x94));
      FUN_004a3d80();
    }
    break;
  }

}
