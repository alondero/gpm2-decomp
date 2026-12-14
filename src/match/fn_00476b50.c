// MATCH: exact
// Oracle function at virtual address 0x00476b50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692f88;
extern unsigned int DAT_00692fdc;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned short DAT_006b4754;
extern short DAT_006dc7e0;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00717e60;
extern unsigned char DAT_00717e64;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_004508b0(void);
undefined4 FUN_00464e40(undefined4 param_1);
int FUN_00476ea0(void);
int FUN_004771b0(void);
int FUN_004e06a0(int param_1);

void FUN_00476b50(void)

{
  struct {
    int copy;
    int count;
    int values [17];
  } s;
  
  s.values[0] = 0;
  s.count = 0;
  s.values[1] = 0x31;
  s.values[2] = 0x32;
  s.values[3] = 0x33;
  s.values[4] = 0x34;
  s.values[5] = 0x35;
  s.values[6] = 0x36;
  s.values[7] = 0x37;
  s.values[8] = 0x38;
  s.values[9] = 0x71;
  s.values[10] = 0x77;
  s.values[0xb] = 0x65;
  s.values[0xc] = 0x72;
  s.values[0xd] = 0x74;
  s.values[0xe] = 0x79;
  s.values[0xf] = 0x75;
  s.values[0x10] = 0x69;
  if (DAT_006dc7e0 == 0) {
    DAT_0069c994 = 1;
  }
  else {
    DAT_0069c994 = 0;
  }
  DAT_0069c994 = 0xffffffff;
  FUN_0044e0e0(FUN_00476ea0,FUN_004771b0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_00717e60,500,0x199,2,0x71,0,9,0);
  FUN_0044e240(0,&DAT_00717e64,0x23a,0x199,2,0x400d,0,1,0);
  for (; s.values[0] < 0xd; s.values[0] = s.values[0] + 1) {
    if ((((&DAT_006dc7e0)[0] + 0) != s.values[0]) && ((&DAT_0069eb3b)[s.values[0] * 0xe78] != '')) {
      if (FUN_00464e40(s.values[0]) == 0) {
        s.copy = s.count;
        s.count = s.count + 1;
        FUN_0044e800(s.values[0],0x28,s.copy * 0x10 + 0x6e,0x14a,0x10);
        *(int *)(&DAT_00692f88 + (DAT_0071760c + -1) * 0x40) = s.values[s.count];
      }
    }
  }
  DAT_00692fdc = s.count;
  FUN_004508b0();
  FUN_0044ead0(0);
  if ((DAT_006b4754 & 8) != 0) {
    FUN_004e06a0(0x23);
  }
}
