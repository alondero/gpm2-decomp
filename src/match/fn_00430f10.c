// MATCH: exact
// Oracle function at virtual address 0x00430f10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b8d80;
extern unsigned char DAT_006b2e34;
extern unsigned char DAT_006b2e36;
extern unsigned char DAT_006b2e40;
extern unsigned char DAT_006b2e42;
extern unsigned char DAT_006b2e46;
extern unsigned int DAT_0071625c;
extern unsigned int _DAT_0069cec0;


void FUN_00430f10(void)

{
  struct {
    int index;
    undefined *values [5];
  } s;
  
  s.index = 0;
  s.values[0] = (undefined *)0xcdfe60;
  s.values[1] = (undefined *)0x895440;
  s.values[2] = &DAT_005b8d80;
  s.values[3] = (undefined *)0x2625a0;
  s.values[4] = (undefined *)0xb71b0;
  _DAT_0069cec0 = (DAT_0071625c / 100) * 0x55;
  for (s.index = 0; s.index < 0x1a; s.index = s.index + 1) {
    *(undefined2 *)(&DAT_006b2e34 + s.index * 0x1a) = 0xe;
    *(undefined4 *)(&DAT_006b2e36 + s.index * 0x1a) = 0;
    *(undefined **)(&DAT_006b2e46 + s.index * 0x1a) =
         s.values[*(short *)(&DAT_006b2e40 + s.index * 0x1a)];
    *(undefined4 *)(&DAT_006b2e42 + s.index * 0x1a) =
         *(undefined4 *)(&DAT_006b2e46 + s.index * 0x1a);
  }
}
