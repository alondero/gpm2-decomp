// MATCH: exact
// Oracle function at virtual address 0x004ef360. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern char DAT_0069eb35;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern char s_okadvice_edy_0071b288[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00451710(void);
int FUN_004ef440(void);
int FUN_004eff60(void);
int FUN_004f0f90(void);
int FUN_004f2070(void);

void FUN_004ef360(undefined4 param_1)

{
  DAT_006dc704 = DAT_006e8ed0;
  DAT_006dd4f8 = 0xb;
  FUN_00403340(s_okadvice_edy_0071b288,DAT_006dc704,0x2940);
  DAT_0069c994 = (int)DAT_006dc7e0;
  switch(param_1) {
  case 0:
    DAT_006e8b04 = (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78];
    FUN_00451710();
    break;
  case 1:
    FUN_004eff60();
    break;
  case 2:
    FUN_004ef440();
    break;
  case 3:
    FUN_004f0f90();
    break;
  case 4:
    FUN_004f2070();
    break;
  }
}
