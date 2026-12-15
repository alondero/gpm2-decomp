// MATCH: exact
// Oracle function at virtual address 0x00451830. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_00451a80(int param_1);

void FUN_00451830(void)

{
  struct {
    int resourcetemp2;
    char *cache8;
    int resourcetemp1;
    char *cache7;
    char *cache6;
    char *cache5;
    char *cache4;
    char *cache3;
    int resourcetemp0;
    char *cache2;
    char *cache1;
    char *cache0;
    int resource;
    int width;
  } frame;
  
  frame.resource = 0x2213;
  FUN_0040bd30(0x2b);
  FUN_00429f90();
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3af6,&DAT_006dace0,0xff);
  frame.cache0 = &DAT_006dace0;
  frame.width = FUN_00406de0(frame.cache0,0x1e,0x41,4,0xb) + 10;
  LoadStringA(DAT_006f7348,0x1775,&DAT_006dace0,0xff);
  frame.cache1 = &DAT_006dace0;
  FUN_00406de0(frame.cache1,frame.width,0x41,6,0xb);
  DAT_006dd4f8 = 0xdc;
  frame.resourcetemp0 = frame.resource;
  frame.resource = frame.resource + 1;
  LoadStringA(DAT_006f7348,frame.resourcetemp0,&DAT_006dace0,0xff);
  frame.cache2 = &DAT_006dace0;
  FUN_004039a0(frame.cache2,0x23,0x69,0);
  LoadStringA(DAT_006f7348,0x1779,&DAT_006dace0,0xff);
  frame.cache3 = &DAT_006dace0;
  FUN_004039a0(frame.cache3,0x23,0x7d,0);
  LoadStringA(DAT_006f7348,0x1776,&DAT_006dace0,0xff);
  frame.cache4 = &DAT_006dace0;
  FUN_004039a0(frame.cache4,0x23,0x91,0);
  LoadStringA(DAT_006f7348,0x1777,&DAT_006dace0,0xff);
  frame.cache5 = &DAT_006dace0;
  FUN_004039a0(frame.cache5,0x23,0xa5,0);
  LoadStringA(DAT_006f7348,0x177a,&DAT_006dace0,0xff);
  frame.cache6 = &DAT_006dace0;
  FUN_004039a0(frame.cache6,0x23,0xb9,0);
  frame.resourcetemp1 = frame.resource;
  frame.resource = frame.resource + 1;
  LoadStringA(DAT_006f7348,frame.resourcetemp1,&DAT_006dace0,0xff);
  frame.cache7 = &DAT_006dace0;
  FUN_004039a0(frame.cache7,200,0xb9,0);
  frame.resourcetemp2 = frame.resource;
  frame.resource = frame.resource + 1;
  LoadStringA(DAT_006f7348,frame.resourcetemp2,&DAT_006dace0,0xff);
  frame.cache8 = &DAT_006dace0;
  FUN_004039a0(frame.cache8,200,0x69,0);
  FUN_00451a80(0);
}
