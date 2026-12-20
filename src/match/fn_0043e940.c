// MATCH: exact
// Oracle function at virtual address 0x0043e940. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_006f7348;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00411340(int param_1);
int FUN_0043ebd0(int param_1,int param_2);

void FUN_0043e940(void)

{
  struct {
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int col1;
    int local_10;
    int local_c;
    int col2;
  } fr;
  
  fr.col1 = 0x14;
  fr.col2 = 0x10e;
  FUN_00411340(0);
  LoadStringA(DAT_006f7348,0x11b3,&DAT_006dace0,0xff);
  fr.slot0 = &DAT_006dace0;
  FUN_00406de0(fr.slot0,0x14,0x1e,0,0xdc);
  fr.local_c = 0x34;
  for (fr.local_10 = 0; fr.local_10 < 6; fr.local_10 = fr.local_10 + 1) {
    LoadStringA(DAT_006f7348,fr.local_10 + 0x11b4,&DAT_006dace0,0xff);
    fr.slot1 = &DAT_006dace0;
    FUN_00406de0(fr.slot1,fr.col1,fr.local_c,0,0xdc);
    FUN_0043ebd0(fr.local_10,0);
    fr.local_c = fr.local_c + 0x14;
  }
  LoadStringA(DAT_006f7348,0x11bb,&DAT_006dace0,0xff);
  fr.slot2 = &DAT_006dace0;
  FUN_00406de0(fr.slot2,fr.col1,0xb1,0,0xdc);
  LoadStringA(DAT_006f7348,0x2674,&DAT_006dace0,0xff);
  fr.slot3 = &DAT_006dace0;
  FUN_00406de0(fr.slot3,fr.col1,0xd5,0,0xdc);
  LoadStringA(DAT_006f7348,0x2675,&DAT_006dace0,0xff);
  fr.slot4 = &DAT_006dace0;
  FUN_00406de0(fr.slot4,fr.col2,0xd1,0,0xdc);
  fr.local_c = 0x34;
  for (fr.local_10 = 0; fr.local_10 < 6; fr.local_10 = fr.local_10 + 1) {
    LoadStringA(DAT_006f7348,fr.local_10 + 0x11bc,&DAT_006dace0,0xff);
    fr.slot5 = &DAT_006dace0;
    FUN_00406de0(fr.slot5,fr.col2,fr.local_c,0,0xdc);
    FUN_0043ebd0(fr.local_10 + 6,0);
    fr.local_c = fr.local_c + 0x14;
  }
  LoadStringA(DAT_006f7348,0x11c2,&DAT_006dace0,0xff);
  fr.slot6 = &DAT_006dace0;
  FUN_00406de0(fr.slot6,fr.col2,0xb1,0,0xdc);
  LoadStringA(DAT_006f7348,0x2767,&DAT_006dace0,0xff);
  fr.slot7 = &DAT_006dace0;
  FUN_00406de0(fr.slot7,fr.col2,0xec,0,0xdc);
}
