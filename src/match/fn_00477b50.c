// MATCH: exact
// Oracle function at virtual address 0x00477b50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern char DAT_00680396;
extern char DAT_0069ec10;
extern unsigned char DAT_006b3d28;
extern int DAT_006be738;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern char DAT_00717e6c;
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_00477ce0(void);
int FUN_00477dc0(void);

void FUN_00477b50(void)

{
  int pp;
  int mm;
  int jj;
  int ww;

  DAT_006b3d28 = 1;
  (&DAT_0069ec10)[DAT_006dc7e0 * 0xe78]++;
  DAT_00680396 = 0;
  DAT_006dc704 = DAT_006be738;
  FUN_0044e0e0(FUN_00477ce0,FUN_00477dc0,FUN_00407550);
  LoadStringA(DAT_006f7348,0x19d2,&DAT_006dace0,0xff);
  pp = (int)&DAT_006dace0;
  FUN_0044e240(0,pp,0x1e,0x50,5,0x69,5,0,0);
  LoadStringA(DAT_006f7348,0x19d3,&DAT_006dace0,0xff);
  mm = (int)&DAT_006dace0;
  FUN_0044e240(1,mm,0x1e,0x78,5,0x65,5,0,0);
  LoadStringA(DAT_006f7348,0x19d7,&DAT_006dace0,0xff);
  jj = (int)&DAT_006dace0;
  FUN_0044e240(2,jj,0x1e,0xa0,5,0x61,8,0,0);
  LoadStringA(DAT_006f7348,0x26bc,&DAT_006dace0,0xff);
  ww = (int)&DAT_006dace0;
  FUN_0044e240(2,ww,0x1e,200,5,0x61,1,0,0);
  FUN_0044e240(0,&DAT_00717e6c,0x23a,0x199,5,0x400d,1,5,0);
  FUN_0044ead0(0);
}
