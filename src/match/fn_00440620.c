// MATCH: exact
// Oracle function at virtual address 0x00440620. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411340(int param_1);
int FUN_00440850(int param_1,int param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00440620(void)

{
  int local_20[8];
  
  FUN_00411340(0);
  if (DAT_0069c998 != 5) {
    FUN_0044ad40(2,2,1);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x11e9,&DAT_006dace0,0xff);
  local_20[5] = (int)&DAT_006dace0;
  FUN_004039a0(local_20[5],0x24,(((DAT_0069c998 == 5) ? -1 : 0) & 0x23) + 0x172,0);
  if (DAT_0069c998 == 5) {
    local_20[7] = 0x10;
  }
  else {
    local_20[7] = 0xd;
  }
  for (local_20[6] = 0; local_20[6] < local_20[7] + 0; local_20[6] = local_20[6] + 1) {
    FUN_00440850(local_20[6],0);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x11ea,&DAT_006dace0,0xff);
  local_20[4] = (int)&DAT_006dace0;
  FUN_004039a0(local_20[4],0x24,DAT_006be744 + 0x16,0);
  if (DAT_0069c998 == 5) {
    LoadStringA(DAT_006f7348,0x11eb,&DAT_006dace0,0xff);
    local_20[3] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[3],DAT_006e8eec + 200,DAT_006be744 + 0x16,0);
    LoadStringA(DAT_006f7348,0x11ed,&DAT_006dace0,0xff);
    local_20[2] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[2],0x1a9,DAT_006be744 + 0x16,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x11ec,&DAT_006dace0,0xff);
    local_20[1] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[1],DAT_006e8eec + 200,DAT_006be744 + 0x16,0);
    LoadStringA(DAT_006f7348,0x11ed,&DAT_006dace0,0xff);
    local_20[0] = (int)&DAT_006dace0;
    FUN_004039a0(local_20[0],0x145,DAT_006be744 + 0x16,0);
  }
}
