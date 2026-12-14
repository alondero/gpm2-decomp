// MATCH: exact
// Oracle function at virtual address 0x0044b210. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0054e6c0;
extern unsigned int DAT_006973dc;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_00717458;
extern unsigned char DAT_0071745c;
extern unsigned char DAT_00717460;
extern char s_callcanc_edy_00717448[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_004066b0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6);
int FUN_00406770(byte param_1);
bool FUN_0044b3c0();
int FUN_0044b5f0(void);
int FUN_0044bad0(void);
undefined4 FUN_00504ca0(void);
int __stdcall DirectPlayEnumerateA_0053a048(int param_1,int param_2);

void FUN_0044b210(void)

{
  struct {
    int cache;
    int zero;
    int saved_be744;
    int center;
    int saved_e8eec;
  } f;
  
  f.zero = 0;
  FUN_00504ca0();
  DAT_0069c994 = DAT_0054e6c0;
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_callcanc_edy_00717448,DAT_006dc704,0x5280);
  LoadStringA(DAT_006f7348,15000,&DAT_006dace0,0xff);
  f.cache = (int)&DAT_006dace0;
  FUN_00405b30(f.cache,0x120,0xe0,0,FUN_0044b5f0,FUN_0044bad0);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  f.center = (DAT_006f734c - 0xa0) >> 1;
  f.saved_e8eec = DAT_006e8eec;
  f.saved_be744 = DAT_006be744;
  DAT_006be744 = 0;
  DAT_006e8eec = DAT_006be744;
  FUN_00405f00(0,&DAT_00717458,0x23a,0x199,2,0x401b,1,7,0);
  FUN_00405f00(0,&DAT_0071745c,500,0x199,2,0x32,0,3,0);
  FUN_00405f00(0,&DAT_00717460,0x1ae,0x199,2,0x31,0,5,0);
  DAT_006e8eec = f.saved_e8eec;
  DAT_006be744 = f.saved_be744;
  FUN_004066b0(10,0,0,1,1,0x4009);
  FUN_004066b0(10,0,0,1,1,0x4009);
  DAT_006973dc = 0;
  DirectPlayEnumerateA_0053a048((int)FUN_0044b3c0,0);
  FUN_00406770(0);
}
