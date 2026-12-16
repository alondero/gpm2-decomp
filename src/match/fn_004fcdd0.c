// MATCH: exact
// Oracle function at virtual address 0x004fcdd0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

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

extern char DAT_0058a610;
extern unsigned int DAT_006dd4f4;
extern char DAT_0058a638;
extern int DAT_006dacd0;
extern int DAT_006f7380;
extern int DAT_00713cf4;
UINT FUN_00408740(HDC param_1,HPALETTE param_2,BOOL param_3);
int FUN_0044dae0(int param_1,int param_2);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void FUN_004fcdd0(void)

{
  struct frame {
    unsigned int counter;
    int first;
    int *entry;
    int saved;
  } f;
  
  f.saved = DAT_006dd4f4;
  f.entry = (int *)&DAT_0058a610;
  f.entry = (int *)&DAT_0058a610 + 10;
  f.first = *f.entry;
  for (f.counter = 10; f.counter < 0xfe; f.counter = f.counter + 1) {
    *f.entry = f.entry[1];
    f.entry = f.entry + 1;
  }
  f.entry[-1] = f.first;
  DAT_00713cf4 = FUN_0044dae0(&DAT_0058a610,0x100);
  FUN_00408740(DAT_006dacd0,DAT_00713cf4,0);
  WinGSetDIBColorTable(DAT_006f7380,0,0x100,&DAT_0058a610);
}
