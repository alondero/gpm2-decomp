// MATCH: exact
// Oracle function at virtual address 0x004f4a50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00007f00;
extern unsigned int DAT_005b0204;
extern unsigned int DAT_006be6fc;
extern unsigned int _DAT_005b01fc;
extern char s_APPICON_0071b348[];
extern char s_ChildClass_0071b330[];
LRESULT FUN_004f5950();


void FUN_004f4a50(void)

{
  WNDCLASSA local_2c;
  
  local_2c.hCursor = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
  local_2c.hIcon = LoadIconA(DAT_006be6fc,s_APPICON_0071b348);
  local_2c.lpszMenuName = (LPCSTR)0x0;
  local_2c.lpszClassName = s_ChildClass_0071b330;
  local_2c.hbrBackground = (HBRUSH)0x6;
  local_2c.hInstance = DAT_006be6fc;
  local_2c.style = 0x1003;
  local_2c.lpfnWndProc = (void *)FUN_004f5950;
  local_2c.cbWndExtra = 0;
  local_2c.cbClsExtra = 0;
  RegisterClassA(&local_2c);
  _DAT_005b01fc = 0;
  DAT_005b0204 = 0;
}
