// MATCH: exact
// Oracle function at virtual address 0x005048f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define calloc calloc_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef calloc
#undef strcpy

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

extern unsigned char DAT_0054e6c0;
extern int DAT_0054e6c4;
extern unsigned char DAT_0054e6e0;
extern unsigned char DAT_0055d430;
extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
extern int DAT_0057b2ca;
extern int DAT_0057b2ce;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_0057b2f2;
extern int DAT_0057b2f6;
extern int DAT_0057b2fa;
extern int DAT_006e932c;
extern unsigned char DAT_0071ba00;
extern int _DAT_0054e6c8;
extern int _DAT_0054e6d0;
extern int _DAT_0054e6d4;
extern int _DAT_0054e6d8;
int FUN_00503d30(int *param_1);
int FUN_00504db0(HINSTANCE param_1);
int calloc();
int strcpy();


int FUN_005048f0(unsigned int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int bVar4;
  int local_10;
  
  bVar4 = 0;
  DAT_0057b2ea = 0;
  DAT_0057b2ee = 0;
  DAT_0057b2c0 = param_2;
  DAT_0057b2c4 = param_1;
  DAT_0057b2f6 = 0;
  DAT_0057b2f2 = 0;
  DAT_0057b2fa = 0;
  DAT_0057b2ce = param_3;
  puVar1 = calloc(1,0x8a6);
  if (puVar1 == (undefined4 *)0x0) {
    return 0;
  }
  else {
    DAT_0057b2ca = puVar1;
  }
  *puVar1 = 0;
    *(undefined4 *)((int)puVar1 + 0x7d6) = 0;
    *(undefined2 *)(puVar1 + 0x1fe) = 0;
    *(undefined4 *)((int)puVar1 + 0x7de) = 0;
    *(undefined4 *)((int)puVar1 + 0x7e6) = 1;
    *(undefined1 *)(puVar1 + 1) = 0;
    *(undefined2 *)((int)puVar1 + 0x7f6) = 0x4b00;
    *(undefined1 *)((int)puVar1 + 0x7f2) = 8;
    *(undefined1 *)((int)puVar1 + 0x7f3) = 2;
    *(undefined1 *)(puVar1 + 0x1fd) = 0x4e;
    *(undefined1 *)((int)puVar1 + 0x7f5) = 1;
    *(undefined4 *)((int)puVar1 + 0x7da) = 0;
    *(undefined4 *)((int)puVar1 + 0x83e) = 0;
    *(undefined4 *)((int)puVar1 + 0x842) = 0;
    *(undefined4 *)((int)puVar1 + 0x846) = 0;
    *(undefined4 *)((int)puVar1 + 0x84a) = 0;
    *(undefined4 *)((int)puVar1 + 0x84e) = 0;
    *(undefined4 *)((int)puVar1 + 0x852) = 0;
    *(undefined4 *)((int)puVar1 + 0x856) = 0;
    *(undefined4 *)((int)puVar1 + 0x85a) = 0;
    *(undefined4 *)((int)puVar1 + 0x7fa) = 0;
    *(undefined4 *)((int)puVar1 + 0x83a) = 0xffffff;
    *(undefined4 *)((int)puVar1 + 0x7ea) = 1;
    *(undefined4 *)((int)puVar1 + 0x7ee) = 1;
    *(undefined4 *)((int)puVar1 + 0x876) = DAT_006e932c;
    *(HANDLE *)((int)puVar1 + 0x86a) = CreateEventA((LPSECURITY_ATTRIBUTES)0x0,1,1,(LPCSTR)0x0);
    if (*(int *)((int)puVar1 + 0x86a) == 0) {
      CloseHandle(*(HANDLE *)((int)puVar1 + 0x8a2));
      CloseHandle(*(HANDLE *)((int)puVar1 + 0x88e));
      return 0;
    }
    DAT_0054e6c4 = 1;
      _DAT_0054e6c8 = 0x4b00;
      _DAT_0054e6d0 = 0x4e;
      _DAT_0054e6d4 = 8;
      _DAT_0054e6d8 = 1;
      strcpy(&(&DAT_0054e6c0)[0x20],&DAT_0071ba00);
      FUN_00503d30(&DAT_0054e6c0);
      for (local_10 = 0; local_10 < 5; local_10 = local_10 + 1) {
        *(undefined4 *)(&DAT_0055d430 + local_10 * 0x32) = 0;
      }
      if (FUN_00504db0(param_1) != 0) {
        bVar4 = 1;
      }
  return bVar4;
}
