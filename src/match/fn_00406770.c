// MATCH: exact
// Oracle function at virtual address 0x00406770. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int (*DAT_006be6f0)();
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_006e9330;
extern unsigned int DAT_006f734c;
extern unsigned char DAT_00713d00;
extern int DAT_00715088;
extern unsigned char DAT_0071508c;
int FUN_00405830(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_00406830(int param_1,byte param_2);
int FUN_004079d0(uint param_1);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00406770(int param_1)

{
  int local_8;
  
  local_8 = 0;
  DAT_006e8ef0 = 0xb;
  _asm test byte ptr DAT_0071508c, 0x20
  _asm jne skip_redraw
  FUN_00405830(DAT_006e8eec,DAT_006be744,DAT_006f734c >> 5,DAT_006e9330 >> 5,&DAT_00713d00);
skip_redraw:
  ;
  DAT_006e8ef0 = 10;
  (*DAT_006be6f0)();
  for (; local_8 + 0 < DAT_00715088; local_8 = local_8 + 1) {
    FUN_00406830(local_8,4);
  }
  FUN_004079d0(5);
  if ((param_1 & 4) == 0) {
    FUN_0044d670(0,0,0x280,0x1cb);
  }
}
