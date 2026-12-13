// MATCH: exact
// Oracle function at virtual address 0x00461290. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb5a;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_006f734c;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00461470(void);
int FUN_004615a0(void);
int FUN_004617c0(int param_1);

void FUN_00461290(void)

{
  int iVar1;

  int local_c;
  int local_8;
  int ff;
  int cc;
  int ss;
  
  local_8 = 0;
  local_c = 0x32;
  if (FUN_004617c0((int)(&DAT_006dc7e0)[0]) == 0) {
    FUN_0044d6a0(0,0,0x280,0x1cc);
    LoadStringA(DAT_006f7348,0x1cd4,&DAT_006e8a00,0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1f13,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,ff,iVar1,0);
  }
  else {
    DAT_0069c994 = -1;
    DAT_0069c998 = 0;
    LoadStringA(DAT_006f7348,0x2432,&DAT_006dace0,0xff);
    ss = (int)&DAT_006dace0;
    FUN_00405b30(ss,0x140,0xe0,0,FUN_00461470,FUN_004615a0);
    FUN_00405c90(1);
    LoadStringA(DAT_006f7348,0x2773,&DAT_006dace0,0xff);
    cc = (int)&DAT_006dace0;
    FUN_00405f00(0,cc,0,0,2,99,1,0,0x5000);
    for (; local_8 < 6; local_8 = local_8 + 1) {
      if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + local_8] == '\x02') {
        FUN_00406630(local_8,0x12,local_c,DAT_006f734c + -0x24,0x12);
        local_c = local_c + 0x12;
        if (DAT_0069c994 == -1) {
          DAT_0069c994 = local_8;
        }
      }
    }
    FUN_00406770(0);
  }
}
