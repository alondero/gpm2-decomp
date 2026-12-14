// MATCH: exact
// Oracle function at virtual address 0x00452b70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0068040c;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_00715090;
int FUN_00406e20(byte param_1);
int FUN_0044ead0(undefined4 param_1);
int FUN_00452f10(uint param_1,int param_2);

void FUN_00452b70(void)

{
  struct {
    int loop;
    int old;
  } f;

  switch(DAT_00715090) {
  case 1:
    DAT_006e8b04 = DAT_0068040c;
    FUN_00406e20(0);
    break;
  case 0:
    FUN_00406e20(0);
    DAT_0069c998 = DAT_006e8b04;
    DAT_0069c998 = -1;
    for (f.loop = 0; f.loop < 0xd; f.loop = f.loop + 1) {
      if (((uint)(byte)(&DAT_0069eb35)[f.loop * 0xe78] == DAT_006e8b04) &&
         ((uint)(byte)(&DAT_0069eb3b)[f.loop * 0xe78] != 2)) {
        DAT_0069c998 = f.loop;
        break;
      }
    }
    FUN_0044ead0(0);
    break;
  default:
    f.old = DAT_006e8b04;
    DAT_006e8b04 = DAT_00715090 - 2;
    FUN_00452f10(f.old,1);
    FUN_00452f10(DAT_006e8b04,1);
    break;
  }
}
