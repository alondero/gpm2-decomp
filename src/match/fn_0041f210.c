// MATCH: exact
// Oracle function at virtual address 0x0041f210. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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
extern unsigned char DAT_006dace0;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern short DAT_00716120;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0041ec30(int param_1,int param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);
int sprintf();

void FUN_0041f210(void)

{
  struct frame {
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int loop_index;
    int base_index;
    int dead_39;
    int dead_e6;
    int bound;
    char text [200];
    undefined4 local_8;
  } f;
  
  f.base_index = 0;
  f.dead_39 = 0x39;
  f.local_8 = 0x99;
  f.dead_e6 = 0xe6;
  FUN_0044ad40(3,0x12,1);
  switch(DAT_006e9328) {
  case 4:
    LoadStringA(DAT_006f7348,0x193e,&DAT_006dace0,0xff);
    f.slot0 = &DAT_006dace0;
    FUN_00406de0(f.slot0,0x14,0x23,0,0xdc);
    break;
  case 5:
    LoadStringA(DAT_006f7348,0x193f,&DAT_006dace0,0xff);
    f.slot1 = &DAT_006dace0;
    FUN_00406de0(f.slot1,0x14,0x23,0,0xdc);
    break;
  case 6:
    LoadStringA(DAT_006f7348,0x1940,&DAT_006dace0,0xff);
    f.slot2 = &DAT_006dace0;
    FUN_00406de0(f.slot2,0x14,0x23,0,0xdc);
    break;
  case 7:
    LoadStringA(DAT_006f7348,0x1941,&DAT_006dace0,0xff);
    f.slot3 = &DAT_006dace0;
    FUN_00406de0(f.slot3,0x14,0x23,0,0xdc);
    break;
  }
  LoadStringA(DAT_006f7348,0x200a,&DAT_006dace0,0xff);
  f.slot4 = &DAT_006dace0;
  sprintf(f.text,f.slot4,DAT_00716120 + 1);
  FUN_00406de0(f.text,0x14,0x14f,0,100);
  if (DAT_0069c994 == 0) {
    f.base_index = 0;
    f.bound = 0xf;
  }
  else {
    f.base_index = 0x10;
    f.bound = 0x1f;
  }
  switch(DAT_006e9328) {
  case 4:
    for (f.loop_index = f.base_index + -1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
      FUN_0041ec30(f.loop_index - f.base_index,0);
    }
    break;
  case 5:
    for (f.loop_index = f.base_index + -1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
      FUN_0041ec30(f.loop_index - f.base_index,0);
    }
    break;
  case 6:
    for (f.loop_index = f.base_index + -1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
      FUN_0041ec30(f.loop_index - f.base_index,0);
    }
    break;
  case 7:
    for (f.loop_index = f.base_index + -1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
      FUN_0041ec30(f.loop_index - f.base_index,0);
    }
    break;
  }
}
