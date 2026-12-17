// MATCH: exact
// Oracle function at virtual address 0x00473900. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069f4e0;
extern char DAT_0069f4e4;
extern char DAT_0069f4e8;
extern char DAT_0069f4f0;
extern char DAT_0069f4f4;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern unsigned char DAT_0069f510;
extern short DAT_006dc7e0;

void FUN_00473900(char param_1)

{
  int local_c;
  int local_8;
  
  if (param_1 == '\0') {
  *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) =
         *(int *)((int)&DAT_0069f500 + DAT_006dc7e0 * 0xe78) +
         *(int *)((int)&DAT_0069f4e4 + DAT_006dc7e0 * 0xe78);
    *(undefined4 *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) = 0;
    local_8 = *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78);
    for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
      *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) =
           *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
           (int)((uint)(byte)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] * local_8) / 0x640;
      local_8 = local_8 - local_8 / 0x20;
    }
    *(int *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78) =
         *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
         *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
    *(uint *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78) =
         (int)((uint)(byte)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] *
              *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)) / 0x640 +
         (*(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) >> 5);
    if (*(uint *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) > 0) {
      (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] = (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] + '\x05';
    }
    *(undefined4 *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) = 0x20;
  }
  else {
    *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) =
         *(int *)((int)&DAT_0069f500 + DAT_006dc7e0 * 0xe78) -
         *(int *)(&DAT_0069f4e8 + DAT_006dc7e0 * 0xe78);
    *(undefined4 *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) = 0;
    local_8 = *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78);
    if (*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) == 0) {
      (&DAT_0069f510)[DAT_006dc7e0 * 0xe78] = 10;
      *(undefined4 *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78) = 0;
      *(undefined4 *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) = 0;
    }
    for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
      *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) =
           *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
           (int)((uint)(byte)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] * local_8) / 0x640;
      local_8 = local_8 - local_8 / 0x20;
    }
    *(int *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78) =
         *(int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78) +
         *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
    *(uint *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78) =
         (int)((uint)(byte)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78] *
              *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)) / 0x640 +
         (*(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) >> 5);
  }
}
