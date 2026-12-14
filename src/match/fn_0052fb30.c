// MATCH: exact
// Oracle function at virtual address 0x0052fb30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
int FUN_004a8dd0(int param_1,int param_2,uint *param_3);
int FUN_00531b40(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int rand();

undefined4 FUN_0052fb30(int param_1,UINT param_2)

{
  int pp;
  int mm;
  int jj;
  int ww;
  undefined1 local_8 [4];
  
  if ((FUN_004a8dd0((int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8),
                    *(undefined1 *)(param_1 * 0x606 + 0x26 + DAT_00638ba8),local_8) == 0 &&
      (10000 < *(uint *)(&DAT_0069f4ec + *(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78))
      ) && ((rand() * 3) / 0x7fff == 0)) {
    if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
      if (DAT_0057b2ee != 0) {
        LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
        pp = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,param_2,&DAT_006dace0,0xff);
        mm = (int)&DAT_006dace0;
        FUN_00531b40((int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8),DAT_006e932c,
                     mm,pp,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
        jj = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,param_2,&DAT_006dace0,0xff);
        ww = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c,ww,jj,0);
      }
      FUN_00475390((int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8),0x18,10000);
    }
    return 0;
  }
  else {
    return 1;
  }
}
