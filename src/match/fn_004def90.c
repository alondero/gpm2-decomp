// MATCH: exact
// Oracle function at virtual address 0x004def90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_0069c994;
extern char DAT_0069f3c8;
extern char DAT_0069f3ca;
extern char DAT_0069f3cc;
extern char DAT_0069f3ce;
extern char DAT_0069f3d0;
extern char DAT_0069f3d2;
extern char DAT_0069f3d4;
extern char DAT_0069f3d6;
extern char DAT_0069f3d8;
extern char DAT_0069f3da;
extern char DAT_0069f3dc;
extern char DAT_0069f3de;
extern char DAT_0069f3e2;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071a8f8;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004037f0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00408860(int param_1);
int FUN_0040bd30(char param_1);
int FUN_004111c0(int param_1,int param_2);
int sprintf();

void FUN_004def90(void)

{
  struct {
    int cache10;
    int cache9;
    int cache8;
    int cache7;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int unused;
    int y;
    unsigned char present;
    char pad[3];
    char text[8];
  } f;

  f.unused = 0;
  f.y = 0x8d;
  f.present = 1;
  FUN_0040bd30(0x29);
  sprintf(f.text,&DAT_0071a8f8,DAT_0069c994 + 0x7cc);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b08,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache1,0x3c,0x3c,4);
  DAT_006dd4f8 = 10;
  FUN_004039a0((int)f.text,0xac,0x7d,9);
  DAT_006dd4f8 = 0xe0;
  FUN_004039a0((int)f.text,0xaa,0x7b,9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x134,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache2,0xf4,0x79,0);
  LoadStringA(DAT_006f7348,0x135,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,0x165,0x79,0);
  LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache4,0x1d5,0x79,0);
  DAT_006dd4f8 = 0xb;
  FUN_004039a0(FUN_00408860((int)*(short *)(&DAT_0069f3c8 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c)),
               0xf4,f.y,0);
  FUN_004039a0(FUN_00408860((int)*(short *)(&DAT_0069f3d0 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c)),
               0x165,f.y,0);
  if (*(short *)(&DAT_0069f3d8 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c) == 0xff) {
    LoadStringA(DAT_006f7348,0x1036,&DAT_006dace0,0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache5,0x1d5,f.y,0);
    f.present = 0;
  }
  else {
    FUN_004039a0(FUN_00408860((int)*(short *)(&DAT_0069f3d8 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c)),
                 0x1d5,f.y,0);
  }
  f.y = f.y + 0x10;
  LoadStringA(DAT_006f7348,0x1037,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,0x40,f.y,0);
  FUN_004037b0((int)*(short *)(&DAT_0069f3cc + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0xf4,f.y,0);
  FUN_004037b0((int)*(short *)(&DAT_0069f3d4 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0x165,f.y,0);
  if (f.present != 0) {
    FUN_004037b0((int)*(short *)(&DAT_0069f3dc + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0x1d5,f.y,0);
  }
  f.y = f.y + 0x10;
  LoadStringA(DAT_006f7348,0x1038,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,0x40,f.y,0);
  FUN_004037b0(*(short *)(&DAT_0069f3ca + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c) + 1,0xf4,f.y,0);
  FUN_004037b0(*(short *)(&DAT_0069f3d2 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c) + 1,0x165,f.y,0);
  if (f.present != 0) {
    FUN_004037b0(*(short *)(&DAT_0069f3da + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c) + 1,0x1d5,f.y,0);
  }
  f.y = f.y + 0x10;
  LoadStringA(DAT_006f7348,0x1039,&DAT_006dace0,0xff);
  f.cache8 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache8,0x40,f.y,0);
  FUN_004037b0((int)*(short *)(&DAT_0069f3ce + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0xf4,f.y,0);
  FUN_004037b0((int)*(short *)(&DAT_0069f3d6 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0x165,f.y,0);
  if (f.present != 0) {
    FUN_004037b0((int)*(short *)(&DAT_0069f3de + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c),0x1d5,f.y,0);
  }
  f.y = f.y + 0x20;
  LoadStringA(DAT_006f7348,0x103a,&DAT_006dace0,0xff);
  f.cache9 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache9,0x40,f.y,0);
  FUN_004037f0(FUN_004111c0((int)DAT_006dc7e0,DAT_0069c994),0xf4,f.y,0);
  f.y = f.y + 0x10;
  LoadStringA(DAT_006f7348,0x103b,&DAT_006dace0,0xff);
  f.cache10 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache10,0x40,f.y,0);
  FUN_004037b0(*(short *)(&DAT_0069f3e2 + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x1c) + 1,0xf4,f.y,0);
}
