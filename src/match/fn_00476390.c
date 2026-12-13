// MATCH: exact
// Oracle function at virtual address 0x00476390. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717e48;
extern char DAT_00717e4c;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476ab0(int param_1,int param_2);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_00476390(int param_1,int param_2)

{
  struct {
    int ff;
    int vv;
    int x;
    int width;
    char buffer[152];
  } local_a8;
  
  FUN_0049d850(0x28,param_1 * 0x10 + 0x136,0x14a,0x10);
  DAT_006dd4f8 = 0xdc;
  local_a8.x = param_1 * 0x10 + 0x136;
  LoadStringA(DAT_006f7348,param_1 + 0x17fc,&DAT_006dace0,0xff);
  local_a8.vv = (int)&DAT_006dace0;
  local_a8.width = FUN_004039a0(local_a8.vv,0x28,local_a8.x,0);
  DAT_006dd4f8 = 0xb;
  sprintf(local_a8.buffer,&DAT_00717e48,FUN_00476ab0((int)DAT_006dc7e0,param_1));
  local_a8.width = FUN_004039a0(local_a8.buffer,local_a8.width + 6,local_a8.x,0);
  DAT_006dd4f8 = 0xdc;
  local_a8.width = FUN_004039a0(&DAT_00717e4c,local_a8.width + 2,local_a8.x,0);
  LoadStringA(DAT_006f7348,0x17ff,&DAT_006dace0,0xff);
  local_a8.ff = (int)&DAT_006dace0;
  local_a8.width = FUN_004039a0(local_a8.ff,local_a8.width + 6,local_a8.x,0);
  if (param_2 != 0) {
    FUN_0044d6a0(0x28,local_a8.x,0x14a,0x10);
  }
}
