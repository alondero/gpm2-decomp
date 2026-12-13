// MATCH: exact
// Oracle function at virtual address 0x00441ce0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb35;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_0071508c;
extern int _DAT_0069c8c8;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_00441df0(void);
int FUN_00442000(void);
int FUN_00449fb0(byte param_1);


void FUN_00441ce0(void)

{
  int iVar1;

  int local_8;
  
  local_8 = 0;
  LoadStringA(DAT_006f7348,0x11e8,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_00405b30(iVar1,0x109,0x180,0,FUN_00441df0,FUN_00442000);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (; local_8 < 0x10; local_8 = local_8 + 1) {
    FUN_004066f0(local_8,DAT_006e8eec + 0x12,local_8 * 0x12 + 0x4e,
                 (&DAT_006e8eec)[0] + DAT_006f734c + -0x12,local_8 * 0x12 + 0x5f);
  }
  _DAT_0069c8c8 = (uint)(byte)(&DAT_0069eb35)[DAT_0069c994 * 0xe78];
  FUN_00406770(0);
}
