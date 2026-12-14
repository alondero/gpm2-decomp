// MATCH: exact
// Oracle function at virtual address 0x00514b30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071bf98;
extern char s__d____0071bf9c[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_00514f50(int param_1);
int sprintf();

void FUN_00514b30(int param_1)

{
  struct {
    int cache5;
    int cache4;
    int cache3;
    int cache1;
    int loop;
    int y;
    int temp;
    int base;
    int uid;
    char text[100];
    int color;
  } f;

  f.loop = 0;
  if (param_1 != 0) {
    FUN_0049d850(0x9a,0xdc,0xbe,0xb4);
    FUN_0049d850(0x32,0xdc,0x46,0xb4);
  }
  f.y = 0x78;
  DAT_006dd4f8 = 0xdc;
  f.base = (uint)*(byte *)(DAT_0069c99c * 0x606 + 0x511 + DAT_00638ba8) * 3 + DAT_0069c99c * 0x606 +
           DAT_00638ba8 + 0x517;
  f.y = 0xe0;
  for (; f.loop < 8; f.loop = f.loop + 1) {
    FUN_00407de0(0x99,f.y - 2,0x152,f.y + 0x12,0xb,10,0);
    if (((uint)*(byte *)(DAT_0069c99c * 0x606 + 0x511 + DAT_00638ba8) == f.loop) &&
        ((uint)*(byte *)f.base != 0)) {
      DAT_006dd4f8 = 100;
      f.color = (int)DAT_006dd4f8;
    }
    else {
      DAT_006dd4f8 = 0xb;
      f.color = (int)DAT_006dd4f8;
    }
    if (f.loop == 7) {
      LoadStringA(DAT_006f7348,0x1ca5,&DAT_006dace0,0xff);
      f.cache1 = (int)&DAT_006dace0;
      FUN_004039a0(f.cache1,0x33,f.y,0);
    }
    else {
      LoadStringA(DAT_006f7348,0x1ca6,&DAT_006dace0,0xff);
      f.cache3 = (int)&DAT_006dace0;
      sprintf(f.text,f.cache3,f.loop + 1);
      f.temp = FUN_004039a0(f.text,0x33,f.y,0);
    }
    if ((uint)*(byte *)(f.loop * 3 + DAT_0069c99c * 0x606 + 0x517 + DAT_00638ba8) != 0) {
      if (f.loop == 7) {
        LoadStringA(DAT_006f7348,0x1ca7,&DAT_006dace0,0xff);
        f.cache4 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache4,0x9c,f.y,0);
      }
      else {
        f.uid = FUN_00514f50((uint)*(byte *)(f.loop * 3 + DAT_0069c99c * 0x606 + 0x517 + DAT_00638ba8));
        LoadStringA(DAT_006f7348,f.uid,&DAT_006dace0,0xff);
        f.cache5 = (int)&DAT_006dace0;
        f.temp = FUN_004039a0(f.cache5,0x9c,f.y,0);
      }
      sprintf(f.text,&DAT_0071bf98,
              (uint)*(byte *)(f.loop * 3 + DAT_0069c99c * 0x606 + 0x518 + DAT_00638ba8));
      f.temp = FUN_00403d00(f.text,0xfa,f.y,0);
      FUN_00476150(0x11b,f.y,0x32,0x10,
                   (int)*(char *)(f.loop * 3 + DAT_0069c99c * 0x606 + 0x519 + DAT_00638ba8),100,0x1c);
      sprintf(f.text,s__d____0071bf9c,
              (int)*(char *)(f.loop * 3 + DAT_0069c99c * 0x606 + 0x519 + DAT_00638ba8));
      DAT_006dd4f8 = (undefined1)f.color;
      f.temp = FUN_00403d00(f.text,0x139,f.y,0);
    }
    f.y = f.y + 0x16;
  }
  if (param_1 != 0) {
    FUN_0044d6a0(0x99,0xdc,0xbe,0xb4);
    FUN_0044d6a0(0x32,0xdc,0x50,0xb4);
  }
}
