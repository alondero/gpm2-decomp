// MATCH: exact
// Oracle function at virtual address 0x004cbca0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
#undef strcpy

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

extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eee6;
extern char DAT_0069eeea;
extern char DAT_0069eeec;
extern char DAT_0069eef0;
extern char DAT_0069eef4;
extern char DAT_0069eef5;
extern short DAT_006adb1c;
extern char DAT_006b3940;
extern char DAT_006e9328;
int FUN_004075d0(void);
int FUN_0041fa00(void);
int rand();
int strcpy();

void FUN_004cbca0(int param_1,int param_2)

{
  int pointer;

  DAT_006e9328 = (undefined1)param_2;
  FUN_0041fa00();
  pointer = (int)&DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34 + 0x3b4;
  *(char *)pointer = 0x20;
  *(char *)(pointer + 6) = 1;
  *(int *)(pointer + 2) = 25000;
  *(int *)(pointer + 8) = 500;
  *(int *)(pointer + 0xc) = 5000;
  *(char *)(pointer + 0x10) = ((rand() * 10) / 0x7fff) +
                              ((rand() * 10) / 0x7fff) + 0x14;
  *(char *)(pointer + 0x11) = (char)((rand() * 5) / 0x7fff);
  FUN_004075d0();
  strcpy((char *)(pointer + 0x12),&DAT_006b3940 + (int)(short)DAT_006adb1c * 0x14);
}
