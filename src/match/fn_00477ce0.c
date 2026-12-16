// MATCH: exact
// Oracle function at virtual address 0x00477ce0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715080;
extern unsigned char DAT_007153fc;
extern char s_td_rad_pcx_00717e70[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
int sprintf();

void FUN_00477ce0(void)

{
  int iVar1;
  int iVar2;

  char local_68 [100];
  
  FUN_00411d80(s_td_rad_pcx_00717e70,0x14);
  FUN_004126e0();
  DAT_00715080 = 0xff;
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b38,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_004039a0(iVar1,0x1e,0x23,4);
  LoadStringA(DAT_006f7348,0x1edc,&DAT_006dace0,0xff);
  iVar2 = (int)&DAT_006dace0;
  sprintf(local_68,iVar2,
          &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14);
  FUN_004039a0(local_68,0x1e,0x118,0);
  (*(unsigned char *)((char *)&DAT_007153fc + 0)) = 0;
}
