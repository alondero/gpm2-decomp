// MATCH: exact
// Oracle function at virtual address 0x004ee970. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGGetDIBPointer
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

extern unsigned int DAT_005b03e0;
extern unsigned int DAT_005b0480;
extern unsigned int DAT_005b04c0;
extern unsigned int DAT_00717604;
HDC FUN_004ee8a0(undefined4 param_1,int param_2);
int __stdcall WinGGetDIBPointer(int, int);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

undefined4 FUN_004ee970(undefined4 param_1)

{
  undefined1 local_42c [1064];
  
  DAT_005b03e0 = (HDC)FUN_004ee8a0(0x140,200);
  if (DAT_005b03e0 != (HDC)0x0) {
    DAT_005b04c0 = SelectObject(DAT_005b03e0,DAT_00717604);
    if (DAT_005b04c0 != (HGDIOBJ)0x0) {
      if (SelectObject(DAT_005b03e0,DAT_005b04c0) != (HGDIOBJ)0x0) {
        DAT_005b0480 = WinGGetDIBPointer(DAT_005b04c0,local_42c);
        if (DAT_005b0480 != 0) {
          WinGSetDIBColorTable(DAT_005b03e0,0,0x100,param_1);
          return 1;
        }
      }
    }
  }
  return 0;
}
