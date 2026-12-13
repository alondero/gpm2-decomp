// MATCH: exact
// Oracle function at virtual address 0x0045d700. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
int FUN_0040bd30(char param_1);
int FUN_00457ed0(int param_1,int param_2);
int FUN_0045e230(char param_1);

void FUN_0045d700(void)

{
  struct {
    byte *third;
    byte *second;
    byte *first;
  } local;

  FUN_0040bd30(0x35);
  FUN_00457ed0(1,0);
  FUN_0045e230(0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b12,&DAT_006dace0,0xff);
  local.first = &DAT_006dace0;
  FUN_004039a0(local.first,0x1e,0x47,4);
  LoadStringA(DAT_006f7348,0x1a90,&DAT_006dace0,0xff);
  local.second = &DAT_006dace0;
  FUN_004039a0(local.second,0x1e,0x62,0);
  LoadStringA(DAT_006f7348,0x1a91,&DAT_006dace0,0xff);
  local.third = &DAT_006dace0;
  FUN_004039a0(local.third,0x1e,0x7e,0);
}
