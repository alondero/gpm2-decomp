// MATCH: exact
// Oracle function at virtual address 0x004d81c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005beb96;
extern char DAT_005beb9a;
extern char DAT_005beb9e;
extern char DAT_005beba2;
extern char DAT_005c80e0;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_0047a3e0(int param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4);
int FUN_004c3df0(void);
int FUN_004d7f60(void);
int FUN_004d8130(int param_1,int param_2,undefined4 param_3);

void FUN_004d81c0(void)

{
  int pp;
  char *jj;
  char *mm;
  
  pp = (int)DAT_006dc7e0;
  switch(DAT_00717610) {
  case 0:
    break;
  case 1:
    DAT_0069c99c = DAT_0069c99c + 1;
    if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) + -1 <= DAT_0069c99c) {
      FUN_0044fe20(1,0);
    }
    DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
    FUN_0044fe90(2,0);
    FUN_004d8130((int)DAT_006dc7e0,DAT_0069c99c,3);
    FUN_0044ead0(0);
    break;
  case 2:
    DAT_0069c99c = DAT_0069c99c + -1;
    if (DAT_0069c99c <= 0) {
      FUN_0044fe20(2,0);
    }
    DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
    FUN_0044fe90(1,0);
    FUN_004d8130((int)DAT_006dc7e0,DAT_0069c99c,3);
    FUN_0044ead0(0);
    break;
  case 3:
    FUN_0047a3e0(*(undefined4 *)(&DAT_005beb96 + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
                 *(undefined4 *)(&DAT_005beb9a + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
                 *(undefined4 *)(&DAT_005beb9e + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
                 *(undefined4 *)(&DAT_005beba2 + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a));
    break;
  case 4:
    LoadStringA(DAT_006f7348,0x9f9,&DAT_006e8a00,0xff);
    mm = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x23a3,&DAT_006dace0,0xff);
    jj = &DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c,jj,mm,0x31) == 1) {
      *(undefined2 *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = 0;
      FUN_004d7f60();
    }
    break;
  case 5:
    FUN_004c3df0();
    break;
  }
}
