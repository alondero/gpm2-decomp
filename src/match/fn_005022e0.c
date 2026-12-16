// MATCH: exact
// Oracle function at virtual address 0x005022e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006515b0;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b4780;

void FUN_005022e0(LPCSTR param_1)

{
  struct frame {
    byte local_30 [24];
    byte *local_18;
    int local_14;
    int local_10;
    uint local_c;
    HFILE local_8;
  } f;
  
  f.local_8 = _lopen(param_1,0);
  if (f.local_8 != -1) {
    _lread(f.local_8,&f.local_c,4);
    _lread(f.local_8,&DAT_0069eb30 + f.local_c * 0xe78,0xe78);
    _lread(f.local_8,&DAT_006515b0 + f.local_c * 0x62,0x62);
    _lread(f.local_8,&DAT_006b4780 + f.local_c * 0x1b0,0x90);
    _lread(f.local_8,(LPVOID)((&DAT_006b4780 + f.local_c * 0x1b0) + 0x90),0x90);
    _lread(f.local_8,(LPVOID)((&DAT_006b4780 + f.local_c * 0x1b0) + 0x120),0x90);
    _lread(f.local_8,f.local_30,0x18);
    f.local_18 = f.local_30;
    for (f.local_10 = 0; f.local_10 < 4; f.local_10 = f.local_10 + 1) {
      f.local_c = (uint)*f.local_18;
      f.local_18 = f.local_18 + 1;
      switch(f.local_10) {
      case 0:
        for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
          *(ushort *)(&DAT_006b3d4c + f.local_14 * 2 + f.local_c * 0x4c) = (ushort)*f.local_18;
          f.local_18 = f.local_18 + 1;
        }
        break;
      case 1:
        for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
          *(ushort *)(&DAT_006ac4fc + f.local_14 * 2 + f.local_c * 0x4c) = (ushort)*f.local_18;
          f.local_18 = f.local_18 + 1;
        }
        break;
      case 2:
        for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
          *(ushort *)(&DAT_006ad16c + f.local_14 * 2 + f.local_c * 0x4c) = (ushort)*f.local_18;
          f.local_18 = f.local_18 + 1;
        }
        break;
      case 3:
        for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
          *(ushort *)(&DAT_0069d25e + f.local_14 * 2 + f.local_c * 0x4e) = (ushort)*f.local_18;
          f.local_18 = f.local_18 + 1;
        }
        break;
      }
    }
    _lclose(f.local_8);
  }
}
