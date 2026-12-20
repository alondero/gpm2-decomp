// MATCH: exact
// Oracle function at virtual address 0x004e2d40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern short DAT_00645d02;
extern int DAT_0069c998;
extern short DAT_0069eb24;
extern char DAT_0069f3e2;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071aa94;
int FUN_004037b0(int a1, int a2, int a3, int a4);
int FUN_00403950(char *param_1, int param_2, int param_3, int param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530();
int FUN_0040bd30(char param_1);
int FUN_004111c0(int param_1, int param_2);
int FUN_0047c3e0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9);
int sprintf();
int strcpy();

void FUN_004e2d40(void)

{
  struct frame {
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int unused_41;
    int loop;
    uint scaledmax;
    int rowy;
    uint helper;
    uint widtharea;
    uint maxval;
    uint step;
    uint barheight;
    int drivers;
    int xbase;
    int ybase;
    char local_68 [92];
    undefined4 local_c;
    uint local_8;
  } f;
  
  f.xbase = 0x1e;
  f.loop = 0;
  f.local_c = 0;
  f.widtharea = 0x10e;
  f.ybase = 0x163;
  f.unused_41 = 0x41;
  f.helper = 0;
  f.maxval = 0;
  FUN_0040bd30(0x3e);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b08,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  FUN_004039a0(f.slot0,0x3c,0x2b,4);
  f.drivers = (uint)DAT_006adb1e;
  if ((DAT_0069eb24 == 0) && (DAT_00645d02 == 10)) {
    f.drivers = f.drivers + 1;
  }
  if (DAT_0069c998 == 0) {
    f.local_8 = 0x10;
    f.rowy = f.ybase;
    DAT_006dd4f8 = 0xb;
    for (f.loop = 0x10; 0 < f.loop; f.loop = f.loop - 1) {
      switch (f.loop) {
      case 1:
        LoadStringA(DAT_006f7348,0x105e,&DAT_006dace0,0xff);
        f.slot1 = &DAT_006dace0;
        strcpy(f.local_68,f.slot1);
        break;
      case 2:
        LoadStringA(DAT_006f7348,0x105f,&DAT_006dace0,0xff);
        f.slot2 = &DAT_006dace0;
        strcpy(f.local_68,f.slot2);
        break;
      case 3:
        LoadStringA(DAT_006f7348,0x1060,&DAT_006dace0,0xff);
        f.slot3 = &DAT_006dace0;
        strcpy(f.local_68,f.slot3);
        break;
      default:
        LoadStringA(DAT_006f7348,0x1061,&DAT_006dace0,0xff);
        f.slot4 = &DAT_006dace0;
        sprintf(f.local_68,f.slot4,f.loop);
        break;
      }
      FUN_00405530(FUN_004039a0(f.local_68,f.xbase,f.rowy - 8,0) + 2,f.rowy + 1,0x3c,f.rowy + 1,10);
      f.rowy = f.rowy - 0x10;
    }
  }
  else {
    for (f.loop = 0; f.loop < (f.drivers + 0); f.loop = f.loop + 1) {
      if ((int)f.maxval < FUN_004111c0((int)DAT_006dc7e0,f.loop)) {
        f.maxval = FUN_004111c0((int)DAT_006dc7e0,f.loop);
      }
    }
    f.local_8 = f.maxval;
    if ((f.maxval / 10) * 10 != f.maxval) {
      f.maxval = ((f.maxval / 10) + 1) * 10;
    }
    f.maxval = f.maxval / 10;
    if ((f.maxval / 10) * 10 != f.maxval) {
      f.maxval = ((f.maxval / 10) + 1) * 10;
    }
    f.step = f.maxval <= 1 ? 1 : f.maxval;
    f.scaledmax = f.step * 10;
    f.rowy = f.ybase;
    f.widtharea = 0xfd;
    DAT_006dd4f8 = 0xb;
    for (f.loop = 0; f.loop < 0xb; f.loop = f.loop + 1) {
      FUN_00405530(FUN_004037b0(f.loop * f.step,f.xbase,f.rowy - 8,0) + 2,f.rowy + 1,f.xbase + 0x1e,f.rowy + 1,10);
      f.rowy = f.rowy - 0x19;
    }
  }
  FUN_00405530(f.xbase + 0x1e,f.ybase + 1,0x23f,f.ybase + 1,10);
  FUN_00405530(f.xbase + 0x1e,f.ybase - f.widtharea,f.xbase + 0x1e,f.ybase + 1,10);
  for (f.loop = 0; f.loop < (f.drivers + 0); f.loop = f.loop + 1) {
    if (DAT_0069c998 == 0) {
      f.barheight = (0xf - *(short *)((unsigned char (*)[0x1c])(&DAT_0069f3e2 + DAT_006dc7e0 * 0xe78))[f.loop]) * 0x10;
    }
    else {
      f.helper = FUN_004111c0((int)DAT_006dc7e0,f.loop);
      f.barheight = ((f.widtharea + 0) * f.helper) / f.scaledmax;
    }
    FUN_0047c3e0(f.loop * 0x23 + 0x3c,f.ybase,0x1e,-f.barheight,8,0xc,0xdc,0xca,0xbc);
    sprintf(f.local_68,&DAT_0071aa94,f.loop + 0x7cc);
    FUN_00403950(f.local_68,f.loop * 0x23 + 0x43,0x168,0);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1062,&DAT_006dace0,0xff);
  f.slot5 = &DAT_006dace0;
  FUN_004039a0(f.slot5,300,400,0);
  DAT_006dd4f8 = 0xdc;
  if (DAT_0069c998 == 0) {
    LoadStringA(DAT_006f7348,0x1063,&DAT_006dace0,0xff);
    f.slot6 = &DAT_006dace0;
    FUN_004039a0(f.slot6,0x3c,0x46,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x1064,&DAT_006dace0,0xff);
    f.slot7 = &DAT_006dace0;
    FUN_004039a0(f.slot7,0x3c,0x46,0);
  }
}
