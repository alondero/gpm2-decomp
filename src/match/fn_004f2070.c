// MATCH: exact
// Oracle function at virtual address 0x004f2070. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_0069eb50;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dfa30;
extern char DAT_006dfa4e;
extern char DAT_006dfae4;
extern int DAT_006e8ed0;
extern char DAT_0071b2d4;
extern char s_okadvice_edy_0071b2c4[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_004e06a0(int param_1);
int FUN_004f2290(void);
int FUN_004f28d0(void);
undefined4 FUN_00511610(uint *param_1,uint *param_2);
int qsort();

void FUN_004f2070(void)

{
  int local_28;
  int local_2c;
  byte abStack_24 [28];
  int local_8;
  
  local_28 = 0;
  local_8 = 0x2f;
  for (local_28 = 0; local_28 < 5; local_28 = local_28 + 1) {
    abStack_24[local_28 * 6] = (byte)local_28;
    *(int *)((int)&local_2c + local_28 * 6) = 10 - *(short *)(&DAT_006dfa4e + local_28 * 0x24);
  }
  qsort(&local_2c,5,6,FUN_00511610);
  DAT_0069c994 = (int)DAT_006dc7e0;
  if (5 < (byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78]) {
    (&DAT_0069eb50)[DAT_0069c994 * 0xe78] = 5;
  }
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_okadvice_edy_0071b2c4,DAT_006dc704,0x2940);
  if (DAT_00645d02 == 10) {
    FUN_0044e0e0(FUN_004f2290,FUN_004f28d0,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_004f2290,FUN_004f28d0,FUN_0040bd00);
  }
  FUN_0044e240(0,&DAT_0071b2d4,0x23a,0x199,0,0x400d,0,1,0);
  for (local_28 = 0; local_28 < 5; local_28 = local_28 + 1) {
    local_8 = local_8 + 0x26;
    FUN_0044e240(abStack_24[local_28 * 6],&DAT_006dfa30 + (uint)abStack_24[local_28 * 6] * 0x24,0x1b
                 ,local_8,5,0,0,0,0);
  }
  local_8 = local_8 + 0x28;
  FUN_0044e240(5,&DAT_006dfa30 + 0xb4,0x1b,local_8,5,0,0,0,0);
  if (DAT_00645d02 == 10) {
    FUN_00450010(0);
  }
  else {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
  FUN_004e06a0(0x1b);
}
