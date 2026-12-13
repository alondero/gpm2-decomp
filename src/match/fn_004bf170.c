// MATCH: exact
// Oracle function at virtual address 0x004bf170. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_005ca150;
extern unsigned char DAT_0069cf0c;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern short DAT_006dc7e0;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1,int *param_2,int *param_3);
int rand();

void FUN_004bf170(void)

{
  int iVar1;
  int local_24;
  int local_20 [6];
  int local_8;
  
  local_8 = 0xc;
  local_20[0] = 3;
  local_20[1] = 4;
  local_20[2] = 5;
  local_20[3] = 0x14;
  local_20[4] = 0x15;
  FUN_004bbf50();
  for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
    if ((&DAT_0069eb3b)[DAT_006dc7e0 * 0xe78] == '\0') {
      for (local_24 = 0; local_24 < 5; local_24 = local_24 + 1) {
        FUN_004bbff0((int)DAT_006dc7e0,local_20 + 5,&local_8);
        iVar1 = local_20[local_24];
        if ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + iVar1] != 0xff) {
          (&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + iVar1] =
               (char)(*(int *)(&DAT_005ca150 + local_20[5] * 8) +
               ((rand() * local_8) / 0x7fff));
          *(undefined4 *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78 + iVar1 * 4) = 0;
          (&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + iVar1] = DAT_0069cf0c + '\x01';
          (&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + iVar1] = DAT_0069cf0c + '\x01';
          (&DAT_0069edf2)[DAT_006dc7e0 * 0xe78 + iVar1] = 0;
        }
      }
    }
  }
}
