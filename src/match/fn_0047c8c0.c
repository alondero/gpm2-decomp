// MATCH: exact
// Oracle function at virtual address 0x0047c8c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern unsigned char DAT_006b9560;
extern unsigned char DAT_006daf00;
extern short DAT_006dc7e0;
extern int DAT_00718150;
extern int DAT_0071819c;
extern int DAT_007181a0;
extern int DAT_007181ec;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0047c8c0(unsigned int param_1)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
    if ((&DAT_00680380)[local_8] == '\0') {
      FUN_004091c0(0,(&DAT_00718150)[local_8] + -4,(&DAT_007181a0)[local_8] + -2,0x28,0x24,
                   &DAT_006b9560);
    }
    if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] != 0xff) {
      FUN_004091c0(0,(&DAT_00718150)[local_8],(&DAT_007181a0)[local_8],0x20,0x20,&DAT_006daf00);
    }
  }
  if (param_1 != 0) {
    FUN_0044d6a0(DAT_00718150,DAT_007181a0,(DAT_0071819c - DAT_00718150) + 0x20,
                 (DAT_007181ec - DAT_007181a0) + 0x20);
  }
}
