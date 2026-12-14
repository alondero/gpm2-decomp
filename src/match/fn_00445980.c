// MATCH: exact
// Oracle function at virtual address 0x00445980. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57e4;
extern unsigned int DAT_006e57ec;
extern unsigned int DAT_006e5824;
extern unsigned int DAT_006e582c;
extern unsigned int DAT_006e5864;
extern unsigned int DAT_006e586c;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00411340(int param_1);
int FUN_00445c10(void);
int FUN_00445cf0(undefined4 param_1,int param_2,int param_3,undefined1 param_4,int param_5, char param_6);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00445980(void)

{
  struct {
    int cccc;
    int cc;
    int ss;
    int ff;
    int local_c;
    int iVar1;
  } s;
  
  s.local_c = 0;
  FUN_00411340(0);
  FUN_0044ad40(3,3,1);
  FUN_0044ad40(4,4,1);
  FUN_0044ad40(5,5,1);
  LoadStringA(DAT_006f7348,0x124c,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  FUN_00406de0(s.ff,0x14,0x38,0,0xdc);
  LoadStringA(DAT_006f7348,0x124d,&DAT_006dace0,0xff);
  s.ss = (int)&DAT_006dace0;
  FUN_00406de0(s.ss,0xb4,0x38,0,0xdc);
  LoadStringA(DAT_006f7348,0x124e,&DAT_006dace0,0xff);
  s.cc = (int)&DAT_006dace0;
  FUN_00406de0(s.cc,0x140,0x38,0,0xdc);
  LoadStringA(DAT_006f7348,0x124f,&DAT_006dace0,0xff);
  s.cccc = (int)&DAT_006dace0;
  FUN_00406de0(s.cccc,0x1cc,0x38,0,0xdc);
  for (; s.local_c < 0xd; s.local_c = s.local_c + 1) {
    DAT_006dd4f8 = 0xdc;
    s.iVar1 = s.local_c * 0x10 + 0x7f;
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[s.local_c * 0xe78] * 0x14,
                 DAT_006e8eec + 0x14,s.iVar1,0);
    FUN_00445cf0(s.local_c,s.local_c,0,0xb,0,0);
    FUN_00445cf0(s.local_c,s.local_c,1,0xb,0,0);
    FUN_00445cf0(s.local_c,s.local_c,2,0xb,0,0);
  }
  for (s.local_c = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
    s.iVar1 = s.local_c * 0x10 + 0x7f;
    FUN_00405530(DAT_006e57e4 + -1,s.iVar1 + 0xf,DAT_006e57ec + -1,s.iVar1 + 0xf,0xe);
    FUN_00405530(DAT_006e5824 + -1,s.iVar1 + 0xf,DAT_006e582c + -1,s.iVar1 + 0xf,0xe);
    FUN_00405530(DAT_006e5864 + -1,s.iVar1 + 0xf,DAT_006e586c + -1,s.iVar1 + 0xf,0xe);
  }
  FUN_00445c10(0);
}
