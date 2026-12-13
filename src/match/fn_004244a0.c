// MATCH: exact
// Oracle function at virtual address 0x004244a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069d241;
extern char DAT_0069d248;
extern char DAT_0069d24c;
extern char DAT_0069d250;
extern char DAT_0069d252;
extern char DAT_006ac4e1;
extern char DAT_006ac4e8;
extern char DAT_006ac4ec;
extern char DAT_006ac4f0;
extern char DAT_006ac4f2;
extern char DAT_006ad151;
extern char DAT_006ad158;
extern char DAT_006ad15c;
extern char DAT_006ad160;
extern char DAT_006ad162;
extern char DAT_006b3d31;
extern char DAT_006b3d38;
extern char DAT_006b3d3c;
extern char DAT_006b3d40;
extern char DAT_006b3d42;
int rand();

void FUN_004244a0(undefined4 param_1,int param_2)

{
  switch(param_1) {
  case 4:
    if ((&DAT_006b3d31)[param_2 * 0x4c] == '\r') {
      if (2 < *(short *)(&DAT_006b3d42 + param_2 * 0x4c)) {
        *(short *)(&DAT_006b3d42 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
      }
      if ('\x02' < (char)(&DAT_006b3d40)[param_2 * 0x4c]) {
        (&DAT_006b3d40)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
      }
      (&DAT_006b3d3c)[param_2 * 0x4c] = 0;
      *(uint *)(&DAT_006b3d38 + param_2 * 0x4c) = (uint)(byte)(&DAT_006b3d3c)[param_2 * 0x4c];
    }
    break;
  case 5:
    if ((&DAT_006ac4e1)[param_2 * 0x4c] == '\r') {
      if (2 < *(short *)(&DAT_006ac4f2 + param_2 * 0x4c)) {
        *(short *)(&DAT_006ac4f2 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
      }
      if ('\x02' < (char)(&DAT_006ac4f0)[param_2 * 0x4c]) {
        (&DAT_006ac4f0)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
      }
      (&DAT_006ac4ec)[param_2 * 0x4c] = 0;
      *(uint *)(&DAT_006ac4e8 + param_2 * 0x4c) = (uint)(byte)(&DAT_006ac4ec)[param_2 * 0x4c];
    }
    break;
  case 6:
    if ((&DAT_006ad151)[param_2 * 0x4c] == '\r') {
      if (2 < *(short *)(&DAT_006ad162 + param_2 * 0x4c)) {
        *(short *)(&DAT_006ad162 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
      }
      if ('\x02' < (char)(&DAT_006ad160)[param_2 * 0x4c]) {
        (&DAT_006ad160)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
      }
      (&DAT_006ad15c)[param_2 * 0x4c] = 0;
      *(uint *)(&DAT_006ad158 + param_2 * 0x4c) = (uint)(byte)(&DAT_006ad15c)[param_2 * 0x4c];
    }
    break;
  case 7:
    if ((&DAT_0069d241)[param_2 * 0x4e] == '\r') {
      if (2 < *(short *)(&DAT_0069d252 + param_2 * 0x4e)) {
        *(short *)(&DAT_0069d252 + param_2 * 0x4e) = (short)((rand() * 3) / 0x7fff);
      }
      if ('\x02' < (char)(&DAT_0069d250)[param_2 * 0x4e]) {
        (&DAT_0069d250)[param_2 * 0x4e] = (char)((rand() * 3) / 0x7fff);
      }
      (&DAT_0069d24c)[param_2 * 0x4e] = 0;
      *(uint *)(&DAT_0069d248 + param_2 * 0x4e) = (uint)(byte)(&DAT_0069d24c)[param_2 * 0x4e];
    }
    break;
  }
}
