// MATCH: partial (masked 90.5%, 8 differ)
// STUCK: clamp sequence stays in eax across both ifs (documented asm-shape pattern)
// Oracle function at virtual address 0x004653a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_00680408;
extern char DAT_0069eb30;
extern char DAT_006b3d28;
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern unsigned int DAT_006e576c;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_004650b0(void);

void FUN_004653a0(void)

{
  int sVar1;
  short *psVar2;
  
  psVar2 = (short *)(&DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + DAT_00680408 * 0x18 + 0x36c);
  switch(DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    break;
  case 1:
    *psVar2 = (DAT_006e576c - DAT_006be730) - 10;
    break;
  case 2:
    (*psVar2)--;
    break;
  case 3:
    (*psVar2)++;
    break;
  }
  if (DAT_00715090 != 0) {
    sVar1 = *psVar2;
    if (sVar1 >= 100) {
      sVar1 = 100;
    }
    if (sVar1 < 1) {
      sVar1 = 0;
    }
    *psVar2 = sVar1;
    DAT_006b3d28 = 1;
    FUN_004650b0();
    FUN_00407470();
  }
}
