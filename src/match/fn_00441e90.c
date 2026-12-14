// MATCH: exact
// Oracle function at virtual address 0x00441e90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069df01;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006f7344;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_0069c8c8;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);


void FUN_00441e90(int param_1,int param_2)

{
  struct {
    int y;
    int x;
  } f;

  f.x = DAT_006e57a4 + 3;
  f.y = param_1 * 0x12 + 0x4e;
  if (param_2 != 0) {
    FUN_00409ad0(f.x,f.y,0xd7,0x10,0x700);
  }
  if (_DAT_0069c8c8 == (param_1 + 0)) {
    DAT_006dd4f8 = 0xdc;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  FUN_004039a0(&DAT_0069e890 + param_1 * 0x14,f.x + 0x1e,f.y,0);
  if (_DAT_0069c8c8 == (param_1 + 0)) {
    FUN_004039a0((&PTR_s_xxxxxxxxxx_007160f0)[(char)(&DAT_0069df01)[param_1 * 0x20]],f.x + 0x8c,
                 f.y,0);
  }
  else {
    FUN_004039a0((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[param_1 * 0x20]],f.x + 0x8c,
                 f.y,0);
  }
  FUN_00405530(DAT_006e57a4,f.y + 0x10,DAT_006e57ac,f.y + 0x10,0xe);
  FUN_004091c0(param_1,f.x,f.y,0x10,0x10,DAT_006f7344 + 0xa000);
  if (param_2 != 0) {
    FUN_0044d6a0(f.x,f.y,0xd7,0x10);
  }
}
