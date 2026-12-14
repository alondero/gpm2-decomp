// MATCH: exact
// Oracle function at virtual address 0x0041ea80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern int DAT_006f734c;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_0041f210(void);
int FUN_0041f5c0(void);
int FUN_004415c0(undefined4 param_1,undefined4 param_2);
int sprintf();

void FUN_0041ea80(void)

{
  struct {
    int cc;
    int ss;
    int ff;
    int index;
    char text[140];
  } s;
  
  s.index = 0;
  DAT_0069c994 = 0;
  DAT_0069c998 = FUN_004415c0((int)DAT_006e9328,(int)DAT_006dc7e0);
  LoadStringA(DAT_006f7348,0x193c,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  sprintf(s.text,s.ff);
  FUN_00405b30(s.text,0x140,0x1a0,4,FUN_0041f210,FUN_0041f5c0);
  DAT_006e8eec = 0x12f;
  DAT_006be744 = 0x1e;
  FUN_00405c90(1);
  LoadStringA(DAT_006f7348,0x12f3,&DAT_006dace0,0xff);
  s.ss = (int)&DAT_006dace0;
  FUN_00405f00(0,s.ss,0x40,0,3,0x6e,1,0,0x4000);
  LoadStringA(DAT_006f7348,0x1ef1,&DAT_006dace0,0xff);
  s.cc = (int)&DAT_006dace0;
  FUN_00405f00(0,s.cc,0xa9,0,2,0x66,2,0,0x4000);
  for (; s.index < 0x10; s.index = s.index + 1) {
    FUN_00406630(s.index,0x12,s.index * 0x10 + 0x37,DAT_006f734c + -0x24,0x14);
  }
  FUN_00406770(0);
}
