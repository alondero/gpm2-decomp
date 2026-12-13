// MATCH: exact
// Oracle function at virtual address 0x00464f30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00680408;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00717ae8;
extern unsigned char DAT_00717aec;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_004073e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_004650b0(void);
int FUN_004653a0(void);

void FUN_00464f30(int param_1)

{
  int pp;
  int mm;
  int jj;
  DAT_00680408 = param_1;
  if (DAT_00680408 == 0) {
    LoadStringA(DAT_006f7348,0x26ca,&DAT_006dace0,0xff);
    pp = (int)&DAT_006dace0;
    FUN_00405b30(pp,0x140,0x8c,0,FUN_004650b0,FUN_004653a0);
  }
  else if (DAT_00680408 == 2) {
    LoadStringA(DAT_006f7348,0x222f,&DAT_006dace0,0xff);
    mm = (int)&DAT_006dace0;
    FUN_00405b30(mm,0x140,0x8c,0,FUN_004650b0,FUN_004653a0);
  }
  else if (DAT_00680408 == 1) {
    LoadStringA(DAT_006f7348,0x2775,&DAT_006dace0,0xff);
    jj = (int)&DAT_006dace0;
    FUN_00405b30(jj,0x140,0x8c,0,FUN_004650b0,FUN_004653a0);
  }
  FUN_00405c90(1);
  FUN_004073e0(0,0xf,0x46,0x6e,0x14);
  FUN_00405f00(0,&DAT_00717ae8,0xaa,0x46,0,0x3d,0,0,8);
  FUN_00405f00(0,&DAT_00717aec,0x96,0x46,0,0x2d,0,0,0x10);
  FUN_00406770(0);
}
