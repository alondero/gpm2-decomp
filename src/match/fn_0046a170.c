// MATCH: exact
// Oracle function at virtual address 0x0046a170. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_006e8ed0;
extern int DAT_006f7378;
extern char s_arrows_edy_00717bdc[];
extern char s_carset_edy_00717ba8[];
extern char s_intmini_edy_00717bc4[];
extern char s_plusneg_edy_00717bd0[];
extern char s_windtunn_edy_00717bb4[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0046a260(void);
int FUN_0050bbd0(undefined4 param_1,int param_2);

void FUN_0046a170(void)

{
  if (DAT_00645d02 == 5) {
    DAT_0069c998 = FUN_0050bbd0(DAT_0069c994,DAT_0069c998);
  }
  else if (DAT_00645d02 == 7) {
  }
  else {
    DAT_0069c998 = 0;
  }
  FUN_00403340(s_carset_edy_00717ba8,DAT_006e8ed0,0x9060);
  FUN_00403340(s_windtunn_edy_00717bb4,DAT_006e8ed0 + 0x7bc0,0x14a0);
  FUN_00403340(s_intmini_edy_00717bc4,DAT_006f7378 + 0x7bc0,300);
  FUN_00403340(s_plusneg_edy_00717bd0,DAT_006f7378 + 0x9060,0x300);
  FUN_00403340(s_arrows_edy_00717bdc,DAT_006e8ed0 + 0x9060,0x5a0);
  FUN_0046a260();
}
