// MATCH: exact
// Oracle function at virtual address 0x004d5f30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define ZEXT24(x) ((unsigned int)(short)(x))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT14(x) ((int)(char)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned short DAT_006dc7e0;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_0071a7c8;
extern char s_NO_SPACE_IN_COMBO_BOX_0071a7cc[];
int FUN_004d6120(int param_1);

undefined4 __stdcall FUN_004d5f30(HWND param_1,uint param_2,uint param_3,int param_4)

{
  struct {
    WPARAM local_c;
    HWND pHVar1;
  } s;
  
  switch((unsigned short)param_2) {
  case 0x110:
    s.pHVar1 = GetDlgItem(param_1,0x3ee);
    for (s.local_c = 0; (int)s.local_c < 2; s.local_c = s.local_c + 1) {
    }
    SendMessageA(s.pHVar1,0x186,0,0);
    s.pHVar1 = GetDlgItem(param_1,0x3ff);
    SendMessageA(s.pHVar1,0x14b,0,0);
    for (s.local_c = 0; (int)s.local_c < 0xe; s.local_c = s.local_c + 1) {
      if (SendMessageA(s.pHVar1,0x143,s.local_c,
                       (LPARAM)(&DAT_0069e0f0 +
                                (uint)(byte)(&DAT_0069eb30)[s.local_c * 0xe78] * 0x14)) != 0) {
        MessageBoxA(DAT_006e932c,s_NO_SPACE_IN_COMBO_BOX_0071a7cc,&DAT_0071a7c8,0);
      }
    }
    SendMessageA(s.pHVar1,0x14e,0,0);
    return 1;
  case 0x111:
    switch((unsigned short)param_3) {
    case 1:
      s.pHVar1 = GetDlgItem(param_1,0x3ff);
      DAT_006dc7e0 = (unsigned short)SendMessageA(s.pHVar1,0x147,0,0);
      s.pHVar1 = GetDlgItem(param_1,0x3ee);
      FUN_004d6120(SendMessageA(s.pHVar1,0x188,0,0));
    case 2:
      EndDialog(param_1,0);
      return 1;
    }
    break;
  }
  return 0;
}
