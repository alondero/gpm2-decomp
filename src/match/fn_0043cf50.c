// MATCH: exact
// Oracle function at virtual address 0x0043cf50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_0071508c;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_0040bd30(char param_1);
int FUN_0043d340(void);
int FUN_0043d3a0(void);
int FUN_00449fb0(byte param_1);

void FUN_0043cf50(void)

{
  int local_38[14];

  FUN_0040bd30(99);
  LoadStringA(DAT_006f7348,0x116c,&DAT_006dace0,0xff);
  local_38[13] = (int)&DAT_006dace0;
  FUN_00405b30(local_38[13],0x1e0,0x120,8,FUN_0043d340,FUN_0043d3a0);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(1);
  LoadStringA(DAT_006f7348,0x254c,(int)&DAT_006dace0,0xff);
  local_38[12] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[12],0,0x3c,6,0x72,2,0,0x400);
  LoadStringA(DAT_006f7348,0x254d,&DAT_006dace0,0xff);
  local_38[11] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[11],0,0x61,6,0x72,3,0,0x400);
  LoadStringA(DAT_006f7348,0x116e,&DAT_006dace0,0xff);
  local_38[10] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[10],0,0x3c,6,100,7,0,0x800);
  LoadStringA(DAT_006f7348,0x116f,&DAT_006dace0,0xff);
  local_38[9] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[9],0,0x61,6,0x65,7,0,0x800);
  LoadStringA(DAT_006f7348,0x1170,&DAT_006dace0,0xff);
  local_38[8] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[8],0,0x86,6,0x6d,7,0,0x800);
  LoadStringA(DAT_006f7348,0x1171,&DAT_006dace0,0xff);
  local_38[7] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[7],0,0xab,6,99,1,0,0x800);
  LoadStringA(DAT_006f7348,0x1172,&DAT_006dace0,0xff);
  local_38[6] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[6],0,0x86,6,0x6d,0xc,0,0x400);
  LoadStringA(DAT_006f7348,0x1173,&DAT_006dace0,0xff);
  local_38[5] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[5],0,0xab,6,0x69,3,0,0x400);
  LoadStringA(DAT_006f7348,0x3b09,&DAT_006dace0,0xff);
  local_38[4] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[4],0x20,0,4,0x6c,1,0,0x4000);
  LoadStringA(DAT_006f7348,0x3b0a,&DAT_006dace0,0xff);
  local_38[3] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[3],0xb2,0,4,0x73,1,0,0x4000);
  LoadStringA(DAT_006f7348,0x3b0b,&DAT_006dace0,0xff);
  local_38[2] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[2],0x140,0,4,0x73,5,0,0x4000);
  LoadStringA(DAT_006f7348,0x1177,&DAT_006dace0,0xff);
  local_38[1] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[1],0,0xd0,6,0x74,1,0,0x400);
  LoadStringA(DAT_006f7348,0x3af1,&DAT_006dace0,0xff);
  local_38[0] = (int)&DAT_006dace0;
  FUN_00405f00(3,local_38[0],0,0xd0,6,0x74,10,0,0x800);
  FUN_00406770(0);
}
