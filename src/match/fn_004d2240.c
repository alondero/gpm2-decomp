// MATCH: exact
// Oracle function at virtual address 0x004d2240. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_00690a42;
extern unsigned char DAT_00690a74;
extern unsigned char DAT_00690aa6;
extern unsigned char DAT_00690ad8;
extern unsigned char DAT_00692f88;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be730;
extern unsigned int DAT_006be734;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00719f48;
extern unsigned char DAT_00719f4c;
extern unsigned char DAT_00719f50;
extern unsigned char DAT_00719f54;
extern unsigned char DAT_00719f60;
extern unsigned char DAT_00719f64;
extern unsigned char DAT_00719f68;
extern unsigned char DAT_00719f6c;
extern unsigned char DAT_00719f70;
extern unsigned char DAT_00719f74;
extern char s_welcome_00719f58[];
int FUN_00407550(void);
int FUN_00407790(undefined4 param_1,undefined4 param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e7c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044e9c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_0046f490(int param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int FUN_00470100(void);
int FUN_004d2660(void);
int FUN_004d2690(void);
int FUN_004d39c0(void);
int strcpy();

void FUN_004d2240(void)

{
  struct frame {
    int saved2;
    int saved1;
    int count;
    int index;
    char keys[12];
  } f;
  
  f.count = 4;
  f.index = 0;
  f.keys[0] = '1';
  f.keys[1] = '2';
  f.keys[2] = '3';
  f.keys[3] = '4';
  f.keys[4] = '5';
  f.keys[5] = '6';
  f.keys[6] = '7';
  f.keys[7] = '8';
  f.keys[8] = '9';
  f.keys[9] = '0';
  f.keys[10] = '-';
  f.keys[11] = '=';
  FUN_0044e0e0((void *)FUN_004d2660,(void *)FUN_004d2690,(void *)FUN_00407550);
  if (DAT_0069c994 == 0) {
    DAT_00690a42 = 0;
    FUN_0046f600(0x15e,0x8c,0x1d6,0x9e,0,0x14,&DAT_00690a10 + 0x32,8);
  }
  else if (DAT_0069c994 == 10) {
    for (f.count = 0; f.count < 0xe; f.count = f.count + 1) {
      FUN_0044e800(f.count,100,f.count * 0xf + 0x3c,100,0xf);
    }
  }
  else if (DAT_0069c994 == 0xb) {
    FUN_0046f600(100,0x8c,200,0x9e,0,0x14,&DAT_00719f48,8);
    FUN_0046f600(100,0xaa,200,0xbc,0,0x14,&DAT_00719f4c,0);
    FUN_0046f600(100,200,200,0xda,0,0x14,&DAT_00719f50,0);
    FUN_0046f600(100,0xe6,200,0xf8,0,0x14,&DAT_00719f54,0);
    strcpy(&DAT_00690a10 + 0x32,s_welcome_00719f58);
    strcpy(&DAT_00690a10 + 100,&DAT_00719f60);
    strcpy(&DAT_00690a10 + 150,&DAT_00719f64);
    strcpy(&DAT_00690a10 + 200,&DAT_00719f68);
    FUN_0044e7c0(0,0x32,0x104,100,0x14,0x400d);
    FUN_0044e7c0(0,0x32,0x122,100,0x14,0x61);
    FUN_0046f600(0xa0,0x122,200,0x134,0,0x14,&DAT_00719f6c,0);
    strcpy(&DAT_00690a10 + (DAT_0071760c - 1) * 5 * 10,&DAT_00719f70);
  }
  else {
    switch (DAT_0069c994) {
    case 2:
      f.count = 9;
      break;
    case 3:
      f.count = 0xb;
      break;
    case 4:
      f.count = 6;
      break;
    }
    for (; 0 < f.count; f.count = f.count + -1) {
      FUN_0044e800(f.index,200,f.index * 0x14 + 0x50,300,0x14);
      *(int *)(&DAT_00692f88 + (f.index + 1) * 0x40) = (int)f.keys[f.index];
      f.index = f.index + 1;
    }
    FUN_0044e800(f.index + 5,0x1b8,0x127,0x82,0x1e);
    *(undefined4 *)(&DAT_00692f88 + (f.index + 1) * 0x40) = 0x400d;
    FUN_00407790((void *)FUN_004d39c0,3);
  }
  FUN_0044e240(0x66,&DAT_00719f74,0x235,0x19d,0,0x401b,0,1,0);
  FUN_0044e9c0(100,0x20a,0x182,0x2c,0x23);
  FUN_0044e9c0(0x65,0,0,0x280,0x1e0);
  FUN_0044ead0(0);
  if (DAT_0069c994 == 0) {
    f.saved1 = DAT_006be730;
    f.saved2 = DAT_006be734;
    DAT_006be730 = DAT_006803a8;
    DAT_006be734 = DAT_006803ac;
    DAT_006e8ef0 = 0xc;
    FUN_00470100();
    FUN_0046f490(1);
    DAT_006be730 = f.saved1;
    DAT_006be734 = f.saved2;
  }
}
