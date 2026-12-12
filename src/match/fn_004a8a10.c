// MATCH: exact
// Oracle function at virtual address 0x004a8a10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4781;
extern unsigned char DAT_006b4782;
extern unsigned char DAT_006b4783;
extern unsigned char DAT_006b4784;
extern unsigned char DAT_006b4785;
extern unsigned char DAT_006b4786;
extern unsigned char DAT_006b4787;
extern unsigned char DAT_006b4788;
extern unsigned char DAT_006b4789;
extern unsigned char DAT_006b478b;
extern unsigned char DAT_006b478c;
extern unsigned char DAT_006b478d;
extern unsigned char DAT_006b478e;
extern unsigned char DAT_006b478f;
extern unsigned char DAT_006b4790;
extern unsigned char DAT_006b4791;
extern unsigned char DAT_006b47ae;
extern unsigned short _DAT_006b4794;


void FUN_004a8a10(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
    *(undefined2 *)(&DAT_006b47ae + local_8 * 2) = 100;
  }
  DAT_006b4780 = 0xf;
  DAT_006b4781 = 0xf;
  DAT_006b4782 = 0xf;
  DAT_006b4783 = 0xf;
  DAT_006b4784 = 0xf;
  DAT_006b4785 = 0xf;
  DAT_006b4786 = 0xf;
  DAT_006b4787 = 0xf;
  DAT_006b4788 = 0xf;
  DAT_006b478b = 5;
  DAT_006b4789 = 0xf;
  DAT_006b478c = 0xf;
  DAT_006b478d = 6;
  DAT_006b478e = 6;
  DAT_006b478f = 5;
  DAT_006b4790 = 1;
  DAT_006b4791 = 5;
  _DAT_006b4794 = 0xffff;
}
