// MATCH: exact
// Oracle function at virtual address 0x0040f7c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
int sprintf();

char * FUN_0040f7c0(int param_1,char *param_2)

{
  struct {
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
  } s;
  switch (param_1) {
  case 1:
    LoadStringA(DAT_006f7348,0x12ce,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    sprintf(param_2,s.slot0,param_1);
    break;
  case 2:
    LoadStringA(DAT_006f7348,0x12cf,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    sprintf(param_2,s.slot1,param_1);
    break;
  case 3:
    LoadStringA(DAT_006f7348,0x12d0,&DAT_006dace0,0xff);
    s.slot2 = &DAT_006dace0;
    sprintf(param_2,s.slot2,param_1);
    break;
  default:
    LoadStringA(DAT_006f7348,0x12d1,&DAT_006dace0,0xff);
    s.slot3 = &DAT_006dace0;
    sprintf(param_2,s.slot3,param_1);
    break;
  }
  return param_2;
}
