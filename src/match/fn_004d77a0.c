// MATCH: exact
// Oracle function at virtual address 0x004d77a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_005beb90;
extern char DAT_005beb92;
extern char DAT_005beb9a;
extern char DAT_005c80e0;
extern unsigned char DAT_0069ed20;
extern short DAT_006dc7e0;
int FUN_004de6b0(int param_1);

void FUN_004d77a0(void)

{
  int local_c;
  int local_8;
  
  for (local_c = 0; *(short *)(&DAT_005c80e0 + (&DAT_006dc7e0)[0] * 2) > local_c; local_c = local_c + 1) {
    if (((*(short *)(&DAT_005beb90 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) == 4) &&
        (*(int *)(&DAT_005beb92 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) == 0)) &&
       ((&DAT_0069ed20)
        [DAT_006dc7e0 * 0xe78 + *(int *)(&DAT_005beb9a + local_c * 0x2a + DAT_006dc7e0 * 0xb7c)] !=
        0xff)) {
      for (local_8 = 0; local_8 < 0x16; local_8 = local_8 + 1) {
        if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_8] == 0xff) {
          *(int *)(&DAT_005beb9a + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) = local_8;
          return;
        }
      }
      *(undefined2 *)(&DAT_005beb90 + local_c * 0x2a + DAT_006dc7e0 * 0xb7c) = 0xffff;
    }
  }
  FUN_004de6b0((int)DAT_006dc7e0);
}
