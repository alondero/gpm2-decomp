// MATCH: exact
// Oracle function at virtual address 0x004d5040. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_005c9495;
int FUN_004d5190(HWND param_1,int param_2);
int FUN_004d54c0(HWND param_1,int param_2);

undefined4 __stdcall FUN_004d5040(HWND param_1,unsigned short param_2,unsigned short param_3,int param_4)

{
  struct {
    int local_c;
    HWND pHVar1;
  } s;
  
  switch (param_2) {
  case 0x110:
    s.pHVar1 = GetDlgItem(param_1,0x3ee);
    for (s.local_c = 0; s.local_c < 0x4e; s.local_c = s.local_c + 1) {
    }
    SendMessageA(s.pHVar1,0x186,0,0);
    FUN_004d54c0(param_1,0);
    return 1;
  case 0x111:
    switch (param_3) {
    case 1:
      EndDialog(param_1,0);
      return 1;
    case 0x3ee:
      s.pHVar1 = GetDlgItem(param_1,0x3ee);
      FUN_004d5190(param_1,DAT_005c9495);
      DAT_005c9495 = SendMessageA(s.pHVar1,0x188,0,0);
      FUN_004d54c0(param_1,DAT_005c9495);
      return 1;
    }
    break;
  }
  return 0;
}
