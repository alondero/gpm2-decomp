// MATCH: exact
// Oracle function at virtual address 0x004bbf50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005ca150;
extern unsigned char DAT_005ca154;
extern unsigned int DAT_005ca174;
extern unsigned char DAT_006b2e40;
extern unsigned int DAT_006b7430;
extern unsigned int _DAT_005ca150;
int FUN_0047e7f0(void);


void FUN_004bbf50(void)

{
  int local_10;
  int local_c;
  int local_8;
  
  local_8 = 0;
  FUN_0047e7f0();
  local_c = 0;
  *(int *)(&DAT_005ca150 + local_8 * 8) = local_c;
  for (local_10 = 0; local_10 < 0x1a; local_10 = local_10 + 1) {
    if (*(short *)(&DAT_006b2e40 + (&DAT_006b7430)[local_10] * 0x1a) != local_c) {
      *(int *)(&DAT_005ca154 + local_8 * 8) = local_10 + -1;
      local_8 = local_8 + 1;
      *(int *)(&DAT_005ca150 + local_8 * 8) = local_10;
      local_c = local_c + 1;
    }
  }
  DAT_005ca174 = 0x1a;
}
