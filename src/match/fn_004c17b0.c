// MATCH: exact
// Oracle function at virtual address 0x004c17b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069f136;
extern unsigned char DAT_0069f156;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00441710(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004c1760(int param_1, int param_2);

undefined4 FUN_004c17b0(int param_1,int param_2)

{
  char *pcVar3;
  char *pcVar4;
  
  if (FUN_004c1760(param_1,param_2) == 0) {
    LoadStringA(DAT_006f7348,0x1aff,&DAT_006e8a00,0xff);
    pcVar3 = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1afe,&DAT_006dace0,0xff);
    pcVar4 = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,pcVar4,pcVar3,0);
    (&DAT_0069f156)[param_1 * 0xe78]++;

    if ((&DAT_0069f156)[param_1 * 0xe78] == '\x19') {
      if (0 < *(short *)(&DAT_006ad162 + FUN_00441710(param_1) * 0x4c)) {
        (*(short *)(&DAT_006ad162 + FUN_00441710(param_1) * 0x4c))--;
      }
    }
    return 0;
  }
  else {
    *(int *)(&DAT_0069f136 + param_1 * 0xe78) = *(int *)(&DAT_0069f136 + param_1 * 0xe78) - param_2;
  }
  return 1;
}
