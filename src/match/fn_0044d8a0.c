// MATCH: exact
// Oracle function at virtual address 0x0044d8a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0067db2a;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_0071755c;
extern unsigned int DAT_0071b33c;
int FUN_004078a0(void);
int FUN_004078d0(void);
int FUN_004f50e0(int param_1);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_004f8950(void);

int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4)

{
  struct {
    int result;
    int second;
    int first;
  } s;
  
  s.first = DAT_0071b33c;
  s.second = DAT_00713d40;
  FUN_004078a0();
  FUN_004f7d80(DAT_0071b33c,DAT_00713d40);
  DAT_0071755c = 1;
  MessageBeep(param_4 & 0xffff);
  s.result = MessageBoxA((HWND)0x0,param_2,param_3,(uint)(ushort)param_4 | 0x2000);
  FUN_004f50e0(0);
  FUN_004f8950();
  DAT_0071755c = 0;
  if (DAT_0067db2a == '\x01') {
    FUN_004078d0();
  }
  return s.result;
}
