// MATCH: exact
// Oracle function at virtual address 0x00440850. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e8eec;
extern unsigned char *PTR_s_Fair_0071cd30;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00440850(int param_1,int param_2)

{
  struct {
    int height;
    int iVar1;
    undefined *local_c;
    undefined *local_8;
  } s;
  
  s.height = 0x14;
  switch(DAT_0069c998) {
  case 1:
    s.local_8 = &DAT_0069e0f0 +
              (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006b3d31)[param_1 * 0x4c] * 0xe78] * 0x14;
    s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006b3d40)[param_1 * 0x4c]];
    break;
  case 2:
    s.local_8 = &DAT_0069e0f0 +
              (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006ac4e1)[param_1 * 0x4c] * 0xe78] * 0x14;
    s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006ac4f0)[param_1 * 0x4c]];
    break;
  case 3:
    s.local_8 = &DAT_0069e0f0 +
              (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_006ad151)[param_1 * 0x4c] * 0xe78] * 0x14;
    s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_006ad160)[param_1 * 0x4c]];
    break;
  case 4:
    s.local_8 = &DAT_0069e0f0 +
              (uint)(byte)(&DAT_0069eb30)[(char)(&DAT_0069d241)[param_1 * 0x4e] * 0xe78] * 0x14;
    s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069d250)[param_1 * 0x4e]];
    break;
  case 5:
    s.local_c = (&PTR_s_Fair_0071cd30)[(char)(&DAT_0069df01)[param_1 * 0x20]];
    break;
  }
  DAT_006dd4f8 = 0xb;
  s.iVar1 = s.height * param_1 + 0x4f;
  if (DAT_0069c998 != 5) {
    FUN_004039a0(s.local_8,DAT_006e8eec + 200,s.iVar1,0);
    FUN_004039a0(s.local_c,0x15d,s.iVar1,0);
  }
  else {
    FUN_004039a0(s.local_c,0x1c1,s.iVar1,0);
  }
  FUN_00405530(DAT_006e57a4,s.iVar1 + 0x10,DAT_006e57ac,s.iVar1 + 0x10,0xe);
  if (param_2 != 0) {
    FUN_0044d6a0(0x15d,s.iVar1,200,s.height);
  }
}
