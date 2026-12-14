// MATCH: exact
// Oracle function at virtual address 0x0040df80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,int param_5);
int FUN_004112e0(void);

void FUN_0040df80(void)

{
  struct {
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
  } s;
  int local_8;
  
  for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
    LoadStringA(DAT_006f7348,local_8 + 0x21f5,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    FUN_00406de0(s.slot0,0x14,local_8 * 0x30 + 0x28,0,0xdc);
  }
  if (FUN_004112e0() != 0) {
    DAT_006dd4f8 = -0x24;
  }
  else {
    DAT_006dd4f8 = -0x24;
  }
  LoadStringA(DAT_006f7348,0x12ad,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_00406de0(s.slot1,0xf7,0x28,0,(int)DAT_006dd4f8);
  LoadStringA(DAT_006f7348,0x12ae,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_00406de0(s.slot2,0xf7,0x38,0,(int)DAT_006dd4f8);
  LoadStringA(DAT_006f7348,0x12af,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_00406de0(s.slot3,0xf7,0x48,0,(int)DAT_006dd4f8);
}
