// MATCH: exact
// Oracle function at virtual address 0x00412a50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern char DAT_006e9328;
extern char s_persbutt_edy_00715ca8[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00413200(void);
int FUN_0041a990(void);
int FUN_0041b090(void);

void FUN_00412a50(undefined4 param_1)

{
  DAT_006dd4f8 = 0xb;
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_persbutt_edy_00715ca8,DAT_006dc704,0x6720);
  switch(param_1) {
  case 0:
    DAT_006e9328 = 4;
    FUN_0041b090();
    break;
  case 1:
    DAT_006e9328 = 5;
    FUN_0041b090();
    break;
  case 2:
    DAT_006e9328 = 6;
    FUN_0041b090();
    break;
  case 3:
    DAT_006e9328 = 7;
    FUN_0041b090();
    break;
  case 4:
    DAT_006e8b04 = (int)DAT_006dc7e0;
    DAT_006e9328 = 8;
    FUN_00413200();
    break;
  case 5:
    FUN_0041a990();
    break;
  }
}
