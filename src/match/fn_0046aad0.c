// MATCH: exact
// Oracle function at virtual address 0x0046aad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern unsigned int DAT_00680f60;
extern unsigned int DAT_0068118c;
extern unsigned char DAT_00690a10;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f6;
extern unsigned char DAT_00717c68;
extern unsigned char DAT_00717c6c;
extern unsigned char DAT_00717c70;
extern unsigned char DAT_00717c74;
int FUN_0044ff50(int param_1);
int sprintf();

void FUN_0046aad0(void)

{
  int iVar1;
  
  DAT_0068118c = (*(short *)(&DAT_006b47ac + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) *
                  0x1fc) / 0x80 + 0x18;
  DAT_00680f60 = 0x152 - *(short *)(&DAT_006b47f2 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
  iVar1 = FUN_0044ff50(4);
  sprintf(&DAT_00690a10 + iVar1 * 0x32,&DAT_00717c68,
          (int)*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  iVar1 = FUN_0044ff50(0x2a);
  sprintf(&DAT_00690a10 + iVar1 * 0x32,&DAT_00717c6c,
          (int)*(short *)(&DAT_006b47f6 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  iVar1 = FUN_0044ff50(0x17);
  sprintf(&DAT_00690a10 + iVar1 * 0x32,&DAT_00717c70,
          (int)*(short *)(&DAT_006b4798 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  iVar1 = FUN_0044ff50(0xd);
  sprintf(&DAT_00690a10 + iVar1 * 0x32,&DAT_00717c74,
          (int)*(short *)(&DAT_006b4796 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
}
