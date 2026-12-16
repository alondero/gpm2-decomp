// MATCH: exact
// Oracle function at virtual address 0x00504db0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_00007f02;
extern unsigned int DAT_0057b2c0;
extern unsigned int DAT_0057b2e2;
extern unsigned int DAT_0057b3d0;
extern unsigned int DAT_006be6fc;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_0071ba08;
extern unsigned char DAT_0071ba0c;
extern char s_CMBClass_0071b9d0[];
extern char s_ChatClass_0071b9b0[];
extern char s_NullClass_0071b9c0[];
extern char s_myedit_0071ba14[];
int FUN_00505210();
LRESULT FUN_005053e0();
int FUN_00505a40();
LRESULT FUN_00505ac0();

uint FUN_00504db0(HINSTANCE param_1)

{
  struct frame {
    HWND hWnd;
    WNDCLASSA local_34;
    uint atom;
    LONG temp;
  } s;
  
  if (param_1 == (HINSTANCE)0x0) {
    param_1 = (HINSTANCE)GetWindowLongA(DAT_0057b2c0,-6);
  }
  s.hWnd = CreateWindowExA(0,&DAT_0071ba0c,&DAT_0071ba08,0x40000000,0,0,0,0,DAT_006e932c,(HMENU)0x0,
                         DAT_006be6fc,(LPVOID)0x0);
  s.temp = GetWindowLongA(s.hWnd,-4);
  DAT_0057b2e2 = s.temp;
  s.local_34.lpfnWndProc = (void *)FUN_00505210;
  s.local_34.hInstance = DAT_006be6fc;
  s.local_34.lpszMenuName = (LPCSTR)0x0;
  s.local_34.lpszClassName = s_myedit_0071ba14;
  s.local_34.style = GetClassLongA(s.hWnd,-0x1a);
  s.local_34.cbClsExtra = GetClassLongA(s.hWnd,-0x14);
  s.local_34.cbWndExtra = GetClassLongA(s.hWnd,-0x12);
  s.local_34.hIcon = (HICON)GetClassLongA(s.hWnd,-0xe);
  s.local_34.hCursor = (HCURSOR)GetClassLongA(s.hWnd,-0xc);
  s.local_34.hbrBackground = (HBRUSH)GetClassLongA(s.hWnd,-10);
  DestroyWindow(s.hWnd);
  s.atom = RegisterClassA(&s.local_34);
  s.local_34.hIcon = (HICON)GetClassLongA(DAT_0057b2c0,-0xe);
  s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
  s.local_34.lpszMenuName = (LPCSTR)0x0;
  s.local_34.lpszClassName = s_CMBClass_0071b9d0;
  s.local_34.hbrBackground = GetStockObject(1);
  s.local_34.hInstance = param_1;
  s.local_34.style = 0x1003;
  s.local_34.lpfnWndProc = (void *)FUN_005053e0;
  s.local_34.cbWndExtra = 0;
  s.local_34.cbClsExtra = 0;
  RegisterClassA(&s.local_34);
  DAT_0057b3d0 = 0;
  s.local_34.hIcon = (HICON)GetClassLongA(DAT_0057b2c0,-0xe);
  s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0,&DAT_00007f02);
  s.local_34.lpszMenuName = (LPCSTR)0x0;
  s.local_34.lpszClassName = s_NullClass_0071b9c0;
  s.local_34.hbrBackground = (HBRUSH)0x6;
  s.local_34.hInstance = param_1;
  s.local_34.style = 0x1003;
  s.local_34.lpfnWndProc = (void *)FUN_00505a40;
  s.local_34.cbWndExtra = 0;
  s.local_34.cbClsExtra = 0;
  RegisterClassA(&s.local_34);
  s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
  s.local_34.hIcon = (HICON)GetClassLongA(DAT_0057b2c0,-0xe);
  s.local_34.lpszMenuName = (LPCSTR)0x0;
  s.local_34.lpszClassName = s_ChatClass_0071b9b0;
  s.local_34.hbrBackground = GetStockObject(1);
  s.local_34.hInstance = param_1;
  s.local_34.style = 0x1003;
  s.local_34.lpfnWndProc = (void *)FUN_00505ac0;
  s.local_34.cbWndExtra = 0;
  s.local_34.cbClsExtra = 0;
  return RegisterClassA(&s.local_34);
}
