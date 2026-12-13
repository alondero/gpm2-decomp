// MATCH: exact
// Oracle function at virtual address 0x0047c780. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern char DAT_0069f29c;
extern char DAT_0069f2a8;
extern short DAT_006dc7e0;
extern char DAT_007181f0;
extern char DAT_00718258;
extern unsigned char DAT_00718480;
int FUN_0047de60(int param_1,int param_2);

void FUN_0047c780(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0x14; local_8 = local_8 + 1) {
    (&DAT_00680380)[local_8] = 1;
    if ((((&DAT_00718480)[local_8] & 4) != 0) &&
       ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] == 0xff)) {
      if ((0x10 - (byte)(&DAT_0069f2a8)[DAT_006dc7e0 * 0xe78] <=
           *(uint *)(&DAT_007181f0 + local_8 * 4)) ||
         ((uint)(byte)(&DAT_0069f2a8)[DAT_006dc7e0 * 0xe78] + (uint)(byte)(&DAT_00718258)[local_8] +
          0xb > *(uint *)(&DAT_0069f29c + DAT_006dc7e0 * 0xe78)) ||
         (FUN_0047de60((int)DAT_006dc7e0,local_8) == 1)) {
        (&DAT_00680380)[local_8] = 0;
      }
    }
  }

}
