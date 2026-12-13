// MATCH: exact
// Oracle function at virtual address 0x00465780. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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
extern int DAT_006be738;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern char DAT_00717b10;
extern char DAT_00717b14;
extern char DAT_00717b18;
extern char DAT_00717b1c;
extern char DAT_00717b20;
extern char DAT_00717b24;
extern char DAT_00717b28;
extern char DAT_00717b2c;
extern char s_testbutt_edy_00717b00[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00465a70(void);
int FUN_00465ab0(void);
int FUN_00467de0(void);
int FUN_004680a0(void);
int memcpy();

void FUN_00465780(int param_1)

{
  int iVar1;

  if (DAT_00645d02 == 7) {
    DAT_006dc704 = DAT_006e8ed0;
  }
  else {
    DAT_006dc704 = DAT_006be738;
  }
  if (param_1 == 4) {
    if (DAT_00645d02 == 7) {
      FUN_0044e0e0(FUN_004680a0,FUN_00467de0,FUN_00465a70);
    }
    else {
      FUN_0044e0e0(FUN_004680a0,FUN_00467de0,FUN_00407550);
    }
  }
  else if (DAT_00645d02 == 7) {
    FUN_0044e0e0(FUN_00465ab0,FUN_00467de0,FUN_00465a70);
  }
  else {
    FUN_0044e0e0(FUN_00465ab0,FUN_00467de0,FUN_00407550);
  }
  if (DAT_00645d02 == 7) {
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00403340(s_testbutt_edy_00717b00,DAT_006dc704,0xce40);
    FUN_0044e240(param_1,&DAT_00717b10,0x23a,0x199,2,0x400d,0,1,0);
    FUN_0044e240(param_1,&DAT_00717b14,500,0x199,2,0x73,0,0x13,0);
    FUN_0044e240(param_1,&DAT_00717b18,0x1ae,0x199,2,(param_1 == 4 ? 2 : 0) + 0x4025,0,3,0);
    FUN_0044e240(param_1,&DAT_00717b1c,0x168,0x199,2,0x75,0,0x11,0);
    FUN_0044e240(param_1,&DAT_00717b20,0x122,0x199,2,0x61,0,0xb,0);
    FUN_0044e240(param_1,&DAT_00717b24,0xdc,0x199,2,0x65,0,9,0);
    FUN_0044e240(param_1,&DAT_00717b28,0x96,0x199,2,0x69,0,7,0);
    if (param_1 == 4) {
      memcpy((void *)(DAT_006dc704 + 0x14a0),(void *)(DAT_006be738 + 0x9060),0x14a0);
    }
    else {
      memcpy((void *)(DAT_006dc704 + 0x14a0),(void *)(DAT_006be738 + 0x7bc0),0x14a0);
    }
    LoadStringA(DAT_006f7348,0x1c93,&DAT_006dace0,0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_0044e240(0,iVar1,0x1d2,0x43,2,100,1,0,0);
  }
  else {
    FUN_0044e240(param_1,&DAT_00717b2c,0x23a,0x199,2,0x400d,0,0xb,0);
  }
  FUN_0044ead0(0);
}
