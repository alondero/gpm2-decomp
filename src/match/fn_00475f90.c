// MATCH: exact
// Oracle function at virtual address 0x00475f90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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


void FUN_00475f90(int param_1,int param_2)

{
  int local_cache;
  local_cache = (int)(0x78 / (int)param_2) * param_1;
  if (local_cache < 10) {
    CreatePen(0,1,0xd0d4f);
    return;
  }
  else if (local_cache < 0x14) {
    CreatePen(0,1,0x81c70);
    return;
  }
  else if (local_cache < 0x1e) {
    CreatePen(0,1,0x80f80);
    return;
  }
  else if (local_cache < 0x28) {
    CreatePen(0,1,0xd1c96);
    return;
  }
  else if (local_cache < 0x32) {
    CreatePen(0,1,0x81cb0);
    return;
  }
  else if (local_cache < 0x3c) {
    CreatePen(0,1,0x833b3);
    return;
  }
  else if (local_cache < 0x46) {
    CreatePen(0,1,0xd17cf);
    return;
  }
  else if (local_cache < 0x50) {
    CreatePen(0,1,0x830d4);
    return;
  }
  else if (local_cache < 0x5a) {
    CreatePen(0,1,0x1454f0);
    return;
  }
  else if (local_cache < 100) {
    CreatePen(0,1,0x3057fa);
    return;
  }
  else if (local_cache < 0x6e) {
    CreatePen(0,1,0x176bf2);
    return;
  }
  else {
    CreatePen(0,1,0x148ff2);
    return;
  }
}
