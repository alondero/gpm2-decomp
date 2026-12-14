// MATCH: exact
// Oracle function at virtual address 0x004fae40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00589fe0;
extern unsigned int DAT_006dfb08;
extern unsigned int DAT_00713cf0;
int FUN_004051f0(int param_1,int param_2);
int FUN_00407920(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044ead0(undefined4 param_1);
int rand();

void FUN_004fae40(void)

{
  struct {
    int loop;
    int y;
    int x;
    int offset;
  } f;
  
  for (f.loop = 0; f.loop < 400; f.loop = f.loop + 1) {
    f.x = (rand() << 6) / 0x7fff;
    f.y = (rand() << 6) / 0x7fff;
    f.offset = f.y * 0x40 + f.x;
    DAT_006dfb08 = (int)*(char *)(f.offset + DAT_00713cf0);
    FUN_004051f0(f.x + 0x113,f.y + 0x4c);
  }
  FUN_0044d6a0(0x113,0x4c,0x40,0x40);
  DAT_00589fe0 = DAT_00589fe0 + 1;
  if (DAT_00589fe0 >= 0x14) {
    FUN_00407920();
    FUN_0044ead0(0);
  }
}
