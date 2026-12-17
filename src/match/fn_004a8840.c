// MATCH: exact
// Oracle function at virtual address 0x004a8840. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#include <windows.h>
#undef atoi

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

extern unsigned short DAT_0066d262;
extern unsigned char DAT_006be700;
extern unsigned short DAT_00718778;
extern unsigned short _DAT_006514ce;
extern unsigned short _DAT_0066d3cc;
int FUN_004a8a10(void);
int FUN_004a8ad0(void);
int atoi();


undefined4 __stdcall FUN_004a8840(HWND param_1,short param_2,short param_3,undefined4 param_4)

{
  HWND control;
  
  switch ((ushort)param_2) {
  case 0x110:
    control = GetDlgItem(param_1,1000);
    CheckDlgButton(param_1,0x3f0,1);
    CheckDlgButton(param_1,0x3f1,1);
    CheckDlgButton(param_1,0x3eb,0);
    CheckDlgButton(param_1,0x3ec,0);
    CheckDlgButton(param_1,0x3ed,1);
    SendMessageA(control,0xc,0,(int)&DAT_006be700);
    return 1;
  case 0x111:
    switch ((ushort)param_3) {
    case 1:
      control = GetDlgItem(param_1,1000);
      SendMessageA(control,0xd,0x28,(int)&DAT_006be700);
      DAT_00718778 = (undefined2)atoi(&DAT_006be700);
      _DAT_0066d3cc = (short)IsDlgButtonChecked(param_1,0x3f0);
      DAT_0066d262 = (short)IsDlgButtonChecked(param_1,0x3f1);
      _DAT_006514ce = (short)IsDlgButtonChecked(param_1,0x3f2);
      if (IsDlgButtonChecked(param_1,0x3eb) != 0) {
        FUN_004a8a10();
      }
      else {
        if (IsDlgButtonChecked(param_1,0x3ec) != 0) {
          FUN_004a8ad0();
        }
      }
      EndDialog(param_1,0);
      return 1;
    }
    break;
  }
  return 0;
}
