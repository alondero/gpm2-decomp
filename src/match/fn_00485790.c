// MATCH: exact
// Oracle function at virtual address 0x00485790. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned int _DAT_00645fcc;
int FUN_004039a0();
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
undefined * FUN_004087b0(int param_1);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_00527180(int param_1);
int sprintf();


void FUN_00485790(void)

{
  struct frame {
    char *slot2;
    char *slot1;
    char *slot0;
    int y;
    int height;
    int x;
    int width;
    char local_68 [100];
  } f;
  
  f.width = 0x6e;
  f.height = 0x44;
  f.x = (int)*(short *)(_DAT_00645fcc * 0x606 + DAT_00638ba8) + 0x14;
  f.y = (int)*(short *)(_DAT_00645fcc * 0x606 + 2 + DAT_00638ba8) + 0x14;
  if (f.x + f.width >= 0x27f) {
    f.x = 0x27f - f.width;
  }
  if (f.y + f.height >= 0x19a) {
    f.y = 0x19a - f.height;
  }
  if (DAT_0066dc37 != '\x05') {
    f.height = f.height - 0x10;
  }
  FUN_00409ad0(f.x,f.y,f.width,f.height,0x700);
  FUN_00407de0(f.x,f.y,f.x + f.width,f.y + f.height,10,10,0);
  f.x = f.x + 3;
  if ((&DAT_0069eb3b)[*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0x19;
  }
  else {
    DAT_006dd4f8 = 0xa;
  }
  if ((&DAT_0069eb3b)[*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
    DAT_006dd4f8 = 0xdc;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  f.y = f.y + 3;
  FUN_004039a0(FUN_004087b0((int)*(short *)(_DAT_00645fcc * 0x606 + 0x22 + DAT_00638ba8)),f.x,f.y,0);
  f.y = f.y + 0x10;
  FUN_004039a0(&DAT_0069e0f0 +
               (uint)(byte)(&DAT_0069eb30)
                           [*(short *)(_DAT_00645fcc * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
               f.x,f.y,0);
  LoadStringA(DAT_006f7348,0x25e6,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  sprintf(f.local_68,f.slot0,FUN_00527180(_DAT_00645fcc));
  f.y = f.y + 0x10;
  FUN_004039a0(f.local_68,f.x,f.y,0);
  if (DAT_0066dc37 == '\x05') {
    if (((*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
        (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
       (*(short *)(_DAT_00645fcc * 0x606 + 6 + DAT_00638ba8) == 0x86)) {
      LoadStringA(DAT_006f7348,0x3b99,&DAT_006dace0,0xff);
      f.slot1 = &DAT_006dace0;
      sprintf(f.local_68,f.slot1);
    }
    else {
      LoadStringA(DAT_006f7348,0x25e7,&DAT_006dace0,0xff);
      f.slot2 = &DAT_006dace0;
      sprintf(f.local_68,f.slot2,*(short *)(_DAT_00645fcc * 0x606 + 0xc + DAT_00638ba8) + 1);
    }
    f.y = f.y + 0x10;
    FUN_004039a0(f.local_68,f.x,f.y,0);
  }
}
