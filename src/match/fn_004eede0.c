// MATCH: partial (masked 99.9%, 0 differ)
// Oracle function at virtual address 0x004eede0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strncpy strncpy_hidden
#include <windows.h>
#undef strncpy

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned int DAT_005b022c;
extern unsigned int DAT_005b0234;
extern unsigned char DAT_005b0240;
extern unsigned char DAT_005b0310;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned int _DAT_005b0228;
int strncpy();


void FUN_004eede0(void)

{
  int iVar1;

  struct {
    int local_18;
    int local_14;
    int bVar1;
    int local_c;
  } s;
  char local_8 [4];
  
  s.local_14 = 0;
  s.local_18 = 0;
  s.local_c = 0;
  s.bVar1 = 0;
  do {
    LoadStringA(DAT_006f7348,s.local_14 + 5000,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
    strncpy(local_8,iVar1,3);
    if (local_8[0] == '-') {
      *(int *)(&DAT_005b0310 + s.local_18 * 4) = s.local_c;
      *(int *)(&DAT_005b0240 + s.local_18 * 4) = s.local_14 - s.local_c;
      s.local_18 = s.local_18 + 1;
      s.local_c = s.local_14 + 1;
    }
    else if (local_8[0] == '!') {
      s.bVar1 = 1;
    }
    s.local_14 = s.local_14 + 1;
  } while (s.bVar1 == 0);
  DAT_005b0234 = s.local_18;
  DAT_005b022c = 0;
  _DAT_005b0228 = 0;
}
