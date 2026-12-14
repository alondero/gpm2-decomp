// MATCH: exact
// Oracle function at virtual address 0x00473450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069f4e0;
extern char DAT_0069f4f0;
extern char DAT_0069f4f4;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern char DAT_0069f510;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717da0;
extern char DAT_00717da4;
extern char DAT_00717dac;
extern char DAT_00717db0;
extern char DAT_00717db4;
extern char DAT_00717db8;
extern char DAT_00717dbc;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int sprintf();

void FUN_00473450(void)

{
  struct {
    int cache8;
    int cache7;
    int cache6;
    int cache5;
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int x;
    char text[152];
    int y;
    int temp;
    int width;
  } f;

  f.x = 0x32;
  f.y = 0x5a;
  f.temp = 0xaa;
  f.width = 0xaa;
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x2256,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache1,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717da0,*(undefined4 *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78),f.temp,f.y,0);
  DAT_006dd4f8 = 0xdc;
  f.y = f.y + 0xe;
  LoadStringA(DAT_006f7348,0x2257,&DAT_006dace0,0xff);
  f.cache2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache2,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  sprintf(f.text,&DAT_00717da4,0x25,(uint)(byte)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78]);
  FUN_004039a0(f.text,f.temp,f.y,0);
  DAT_006dd4f8 = 0xdc;
  f.y = f.y + 0xe;
  LoadStringA(DAT_006f7348,0x2258,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache3,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717dac,*(undefined4 *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78),f.temp,f.y,0);
  DAT_006dd4f8 = 100;
  f.y = f.y + 0xe;
  LoadStringA(DAT_006f7348,0x2259,&DAT_006dace0,0xff);
  f.cache4 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache4,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717db0,*(undefined4 *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78),f.temp,f.y,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x225a,&DAT_006dace0,0xff);
  f.cache5 = (int)&DAT_006dace0;
  f.temp = FUN_004039a0(f.cache5,f.x,0x93,0);
  f.temp = f.temp + 10;
  DAT_006dd4f8 = 0xb;
  FUN_004037b0(*(undefined4 *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78),f.temp,0x93,0);
  DAT_006dd4f8 = 100;
  f.y = f.y + 0x2a;
  LoadStringA(DAT_006f7348,0x225b,&DAT_006dace0,0xff);
  f.cache6 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache6,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717db4,*(undefined4 *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78),f.width,f.y,0);
  DAT_006dd4f8 = 0xdc;
  f.y = f.y + 0xe;
  LoadStringA(DAT_006f7348,0x225c,&DAT_006dace0,0xff);
  f.cache7 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache7,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717db8,
               *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) -
               *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78),f.width,f.y,0);
  DAT_006dd4f8 = 0xdc;
  f.y = f.y + 0xe;
  LoadStringA(DAT_006f7348,0x225d,&DAT_006dace0,0xff);
  f.cache8 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache8,f.x,f.y,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a61e0(&DAT_00717dbc,*(undefined4 *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78),f.width,f.y,0);
}
