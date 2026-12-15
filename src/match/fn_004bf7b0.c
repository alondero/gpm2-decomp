// MATCH: exact
// Oracle function at virtual address 0x004bf7b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb30;
#pragma pack(push,1)
struct timing_entry_004bf7b0 { int value; char pad[2]; };
#pragma pack(pop)
extern struct timing_entry_004bf7b0 DAT_006b2250[];
extern unsigned char DAT_00715f80;

undefined4 FUN_004bf7b0(int param_1,int param_2)

{
  struct {
    int slot;
    int found;
    byte *part;
  } f;

  f.slot = 0;
  f.part = (byte *)((int)(&DAT_0069eb30 + param_1 * 0xe78 + param_2 * 0x10) + 0x63c);
  f.found = 0;
  if ((param_2 != 10) && (param_2 != 0x12)) {
    for (; f.slot < 0x10; f.slot = f.slot + 1) {
      if (((DAT_006b2250[(param_2 + 0) * 0x10 + f.slot].value >= 0) &&
          ((byte)(&DAT_00715f80)[param_2] - 1 == (uint)*f.part)) &&
         ((byte)(&DAT_00715f80)[param_2] - 1 != f.slot)) {
        *f.part = (byte)f.slot;
        f.found = 1;
        goto end;
      }
      else {
        f.part = f.part + 1;
      }
    }
  }
end:
  return f.found;
}
