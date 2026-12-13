// MATCH: exact
// Oracle function at virtual address 0x004bbba0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
undefined4 FUN_00464a80(int param_1,int param_2,int param_3);
int FUN_00464cd0(int param_1,int param_2,int param_3);
int rand();

void FUN_004bbba0(void)

{
  struct {
    int iVar1;
    int local_10;
    int local_c;
    int local_8;
  } s;
  
  if ((rand() * 3) / 0x7fff == 0) {
    s.local_10 = 0;
    do {
      s.local_8 = (rand() * 0xd) / 0x7fff;
      if (((&DAT_0069eb3b)[s.local_8 * 0xe78] != '\0') || ((byte)(&DAT_0069f2a6)[s.local_8 * 0xe78] < 3)
         ) {
        s.local_8 = -1;
        s.local_10 = s.local_10 + 1;
        if (s.local_10 == 0x32) {
          return;
        }
      }
    } while (s.local_8 == -1);
    s.local_10 = 0;
    do {
      s.local_c = (rand() * 0xd) / 0x7fff;
      if (((&DAT_0069eb3b)[s.local_c * 0xe78] != '\0') ||
         ((int)(uint)(byte)(&DAT_0069f2a6)[s.local_c * 0xe78] < s.local_8)) {
        s.local_c = -1;
        s.local_10 = s.local_10 + 1;
        if (s.local_10 == 0x32) {
          return;
        }
      }
    } while (s.local_c == -1);
    s.iVar1 = FUN_00464cd0(s.local_8,s.local_c,0xffffffff);
    if (((s.iVar1 != -1) && (s.iVar1 != 10)) && (s.iVar1 != 0x12)) {
      FUN_00464a80(s.local_c,s.local_8,s.iVar1);
    }
  }
}
