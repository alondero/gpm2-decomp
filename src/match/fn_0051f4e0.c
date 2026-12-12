// MATCH: exact
// Oracle function at virtual address 0x0051f4e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern char DAT_0068ec6e;
extern char DAT_006907c2;

void FUN_0051f4e0(int param_1,int param_2)

{
  *(short *)(param_1 * 0x606 + DAT_00638ba8) =
       (&DAT_0068ec6a)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] + -4;
  *(undefined2 *)(param_1 * 0x606 + 0x508 + DAT_00638ba8) =
       *(undefined2 *)(param_1 * 0x606 + DAT_00638ba8);
  *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
       (&DAT_0068ec6c)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] + -4;
  *(undefined2 *)(param_1 * 0x606 + 0x50a + DAT_00638ba8) =
       *(undefined2 *)(param_1 * 0x606 + 2 + DAT_00638ba8);
  *(undefined2 *)(param_1 * 0x606 + 10 + DAT_00638ba8) =
       *(undefined2 *)(&DAT_0068ec6e + *(short *)(&DAT_006907c2 + param_2 * 2) * 0xe);
  *(undefined2 *)(param_1 * 0x606 + 0x2c + DAT_00638ba8) = 0;
  *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) = *(short *)(&DAT_006907c2 + param_2 * 2) + 1;
  *(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8) =
       (short)((*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 0xbe) / DAT_0068ec62);
}
