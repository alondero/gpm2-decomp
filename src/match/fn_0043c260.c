// MATCH: exact
// Oracle function at virtual address 0x0043c260. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern char DAT_0069eb3b;
extern char DAT_0069f98a;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern char DAT_00716256;
extern int DAT_00717610;
extern short _DAT_00716254;
int FUN_00406e20(byte param_1);
int FUN_0043b8a0(void);
int FUN_0043c0e0(int param_1,int param_2);
int FUN_0043c3a0(void);
int FUN_0043cc80(void);


void FUN_0043c260(void)

{
  struct {
    int value;
    int old;
  } f;

  switch(DAT_00715090) {
  case 0:
    FUN_00406e20(4);
    DAT_0069eb3b = 0;
    (&DAT_0069eb3b)[DAT_0069c994 * 0xe78] = 1;
    _DAT_00716254 = 10;
    (&DAT_0069f98a)[DAT_0069c994 * 0xe78] = DAT_00716256;
    FUN_0043c3a0();
    FUN_0043cc80();
    break;
  case 1:
    FUN_00406e20(4);
    FUN_0043b8a0();
    break;
  default:
    f.old = DAT_0069c994;
    if ((int)(char)DAT_006e8ef0 == 10) {
      f.value = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      f.value = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    DAT_0069c994 = f.value - 2;
    _asm mov eax, dword ptr [ebp - 4]
    _asm cmp dword ptr [DAT_0069c994], eax
    _asm je skip_race_update
    FUN_0043c0e0(f.old,1);
    FUN_0043c0e0(DAT_0069c994,1);
skip_race_update:
    break;
  }
}
