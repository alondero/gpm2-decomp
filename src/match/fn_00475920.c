// MATCH: exact
// Oracle function at virtual address 0x00475920. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_00717e20;
extern unsigned char DAT_00717e24;
extern unsigned char DAT_00717e28;
extern unsigned char DAT_00717e2c;
extern unsigned char DAT_00717e30;
extern unsigned char DAT_00717e34;
extern unsigned char DAT_00717e38;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
int FUN_00475b50(void);
int FUN_00476650(void);
int FUN_004e06a0(int param_1);

void FUN_00475920(void)

{
  struct frame {
    int row;
    int xbase;
    int ypos;
    undefined4 local_4c [18];
  } f;
  
  f.local_4c[0] = 0x31;
  f.local_4c[1] = 0x71;
  f.local_4c[2] = 0x32;
  f.local_4c[3] = 0x77;
  f.local_4c[4] = 0x33;
  f.local_4c[5] = 0x65;
  f.local_4c[6] = 0x34;
  f.local_4c[7] = 0x72;
  f.local_4c[8] = 0x35;
  f.local_4c[9] = 0x74;
  f.local_4c[10] = 0x36;
  f.local_4c[0xb] = 0x79;
  f.local_4c[0xc] = 0x37;
  f.local_4c[0xd] = 0x75;
  f.local_4c[0xe] = 0x38;
  f.local_4c[0xf] = 0x69;
  f.local_4c[0x10] = 0x39;
  f.local_4c[0x11] = 0x6f;
  FUN_0044e0e0((void *)FUN_00475b50,(void *)FUN_00476650,(void *)FUN_0040bd00);
  FUN_0044e240(0,&DAT_00717e20,0x1ae,0x199,2,0x4025,1,0x11,0);
  FUN_0044e240(0,&DAT_00717e24,500,0x199,2,0x4027,1,0x13,0);
  FUN_0044e240(0,&DAT_00717e28,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044e240(0,&DAT_00717e2c,0x118,0x53,0,0x3d,0,0,8);
  FUN_0044e240(0,&DAT_00717e30,0x104,0x53,0,0x2d,0,0,0x10);
  for (f.row = 0; f.row < 9; f.row = f.row + 1) {
    f.xbase = 0x82;
    f.ypos = f.row * 0x14 + 0x82;
    FUN_0044e240(0,&DAT_00717e34,f.xbase + 0xd2,f.ypos - 2,0,f.local_4c[f.row * 2],0,0,8);
    FUN_0044e240(0,&DAT_00717e38,f.xbase + 0xbe,f.ypos - 2,0,f.local_4c[f.row * 2 + 1],0,0,0x10);
    FUN_0044e980(0,f.xbase + 0x46,f.ypos,0x78,0x10);
  }
  FUN_004508b0();
  FUN_0044ead0(0);
  if (DAT_0069c994 == 0) {
    FUN_004e06a0(0x21);
  }
}
