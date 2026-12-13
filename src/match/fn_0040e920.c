// MATCH: exact
// Oracle function at virtual address 0x0040e920. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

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

extern unsigned char DAT_0069c880;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006b4748;
extern unsigned char DAT_006b4757;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071540c;
extern unsigned char DAT_007159a0;
extern unsigned char DAT_007159a4;
extern unsigned char DAT_007159a8;
extern unsigned char DAT_007159ac;
extern unsigned char DAT_007159b0;
extern unsigned int DAT_0071760c;
extern unsigned int _DAT_006ba648;
extern char s_cfghots_edy_00715994[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550(void);
int FUN_0040ec50(void);
int FUN_0040ed20(void);
int FUN_0040f100(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e800(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0044ead0(undefined4 param_1);
int memset();


void FUN_0040e920(void)

{
  int ff;
  char *ss;
  char *local_c8;
  undefined4 local_c4 [48];
  
  ff = 0;
  DAT_0071540c = DAT_006b4757;
  for (; ff < 10; ff = ff + 1) {
    *(ushort *)(&DAT_0069c880 + ff * 4) = (ushort)(byte)(&DAT_006b4748)[ff];
  }
  FUN_0040ed20();
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_cfghots_edy_00715994,DAT_006dc704,0x7bc0);
  FUN_0044e0e0(FUN_0040ec50,FUN_0040f100,FUN_00407550);
  FUN_0044e240(10,&DAT_007159a0,500,0x199,0,0x401b,0,3,0);
  FUN_0044e240(1,&DAT_007159a4,0x23a,0x199,0,0x400d,0,1,0);
  FUN_0044e240(0xb,&DAT_007159a8,0x1ae,0x199,0,0x72,0,5,0);
  LoadStringA(DAT_006f7348,0x1d60,&DAT_006dace0,0xff);
  local_c8 = &DAT_006dace0;
  FUN_0044e240(2,local_c8,300,0x172,4,0x75,0xb,0,0);
  LoadStringA(DAT_006f7348,0x1d61,&DAT_006dace0,0xff);
  ss = &DAT_006dace0;
  FUN_0044e240(3,ss,0x1ae,0x172,4,100,0xb,0,0);
  FUN_0044e240(6,&DAT_007159ac,0x1e,0x172,1,0,0,(((DAT_0071540c == '\0') ? -1 : 0) & 0xfffffffe) + 0x5b,
               0x8000);
  for (ff = 0; ff < 3; ff = ff + 1) {
    FUN_0044e800(4,ff * 0xc3 + 0x4b,0x42,0x92,0x118);
  }
  memset(local_c4,0,0xc0);
  for (ff = 0; ff < 10; ff = ff + 1) {
    local_c4[ff] = 1;
  }
  _DAT_006ba648 = DAT_0071760c;
  for (ff = 0; ff < 0x2a; ff = ff + 1) {
    FUN_0044e240(5,&DAT_007159b0,(ff / 0xe) * 0xc3 + 0x32,(ff % 0xe) * 0x14 + 0x42,1,0,0
                 ,((((&DAT_006ba681)[ff * 2] == '\0') ? -1 : 0) & 0xfffffffe) + 0x5b,0x8000);
  }
  DAT_0069c994 = 0;
  FUN_0044ead0(0);
}
