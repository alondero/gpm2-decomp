// MATCH: exact
// Oracle function at virtual address 0x004bbd30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005ca150;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern short DAT_006dc7e0;
extern short DAT_00716120;
int FUN_004bbf50(void);
int FUN_004bbff0(int param_1,int *param_2,int *param_3);
int rand();

void FUN_004bbd30(void)

{
  struct {
    int choice;
    int vals[7];
  } s;
  
  s.vals[6] = 0xc;
  s.vals[5] = 0;
  s.vals[0] = 3;
  s.vals[1] = 4;
  s.vals[2] = 5;
  s.vals[3] = 0x14;
  s.vals[4] = 0x15;
  if ((DAT_00716120 == 0x7cc) && (DAT_0069eb24 < 3)) {
  }
  else {
    FUN_004bbf50();
    for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
      if ((&DAT_0069eb3b)[DAT_006dc7e0 * 0xe78] == 0) {
        FUN_004bbff0((int)DAT_006dc7e0,s.vals + 5,s.vals + 6);
        s.choice = s.vals[(rand() * 5) / 0x7fff];
        if ((byte)(&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.choice] == 0xff) {
          (&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + s.choice] =
               (char)(*(int *)(&DAT_005ca150 + s.vals[5] * 8) +
               ((rand() * s.vals[6]) / 0x7fff));
          ((undefined4 *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78))[s.choice] = 0;
          (&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + s.choice] =
               (byte)(DAT_0069cf0c - DAT_0069eb24) + 1;
          (&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + s.choice] =
               (byte)(DAT_0069cf0c - DAT_0069eb24) + 1;
          (&DAT_0069edf2)[DAT_006dc7e0 * 0xe78 + s.choice] = 0;
        }
      }
    }
  }

}
