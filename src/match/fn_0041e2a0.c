// MATCH: exact
// Oracle function at virtual address 0x0041e2a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069d241;
extern char DAT_0069d244;
extern char DAT_0069d248;
extern char DAT_0069d254;
extern char DAT_0069d256;
extern char DAT_0069d25a;
extern char DAT_0069d25e;
extern char DAT_0069d268;
extern char DAT_0069ed00;
extern char DAT_006ac4e4;
extern char DAT_006ac4e8;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006ac4fc;
extern char DAT_006ac506;
extern char DAT_006ad154;
extern char DAT_006ad158;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006ad16c;
extern char DAT_006ad176;
extern char DAT_006b3d34;
extern char DAT_006b3d38;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern char DAT_006b3d4c;
extern char DAT_006b3d56;
extern int DAT_006b7430;
extern char DAT_006e9328;

void FUN_0041e2a0(void)

{
  struct frame {
    int max2;
    int inner;
    int tyre;
    int value;
    int value2;
    int outer;
    int min2;
    int min1;
    int out;
    int max1;
  } f;
  
  f.out = 0;
  for (f.outer = 0; f.outer < 7; f.outer = f.outer + 1) {
    f.min1 = 999999;
    f.min2 = 0x7f;
    f.max1 = 0;
    f.max2 = 0;
    for (f.inner = 0; f.inner < 0x20; f.inner = f.inner + 1) {
      switch(DAT_006e9328) {
      case 4:
        if (f.outer < 5) {
          f.value = *(int *)(&DAT_006b3d56 + f.outer * 4 + f.inner * 0x4c);
          f.value2 = (int)*(short *)(&DAT_006b3d4c + f.outer * 2 + f.inner * 0x4c);
        }
        else if (f.outer == 5) {
          f.value = *(int *)(&DAT_006b3d34 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006b3d44 + f.inner * 0x4c);
        }
        else {
          f.value = *(int *)(&DAT_006b3d38 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006b3d48 + f.inner * 0x4c);
        }
        break;
      case 5:
        if (f.outer < 5) {
          f.value = *(int *)(&DAT_006ac506 + f.outer * 4 + f.inner * 0x4c);
          f.value2 = (int)*(short *)(&DAT_006ac4fc + f.outer * 2 + f.inner * 0x4c);
        }
        else if (f.outer == 5) {
          f.value = *(int *)(&DAT_006ac4e4 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006ac4f4 + f.inner * 0x4c);
        }
        else {
          f.value = *(int *)(&DAT_006ac4e8 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006ac4f8 + f.inner * 0x4c);
        }
        break;
      case 6:
        if (f.outer < 5) {
          f.value = *(int *)(&DAT_006ad176 + f.outer * 4 + f.inner * 0x4c);
          f.value2 = (int)*(short *)(&DAT_006ad16c + f.outer * 2 + f.inner * 0x4c);
        }
        else if (f.outer == 5) {
          f.value = *(int *)(&DAT_006ad154 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006ad164 + f.inner * 0x4c);
        }
        else {
          f.value = *(int *)(&DAT_006ad158 + f.inner * 0x4c);
          f.value2 = *(int *)(&DAT_006ad168 + f.inner * 0x4c);
        }
        break;
      case 7:
        f.tyre = (int)(char)(&DAT_0069d241)[f.inner * 0x4e];
        if (f.outer < 5) {
          f.value = *(int *)(&DAT_0069d268 + f.outer * 4 + f.inner * 0x4e);
          f.value2 = (int)*(short *)(&DAT_0069d25e + f.outer * 2 + f.inner * 0x4e);
        }
        else if ((f.outer == 5) && (f.tyre < 0xd)) {
          f.value = *(int *)(&DAT_0069d244 + f.inner * 0x4e);
          *(uint *)(&DAT_0069d256 + f.inner * 0x4e) =
               ((uint)(byte)(&DAT_0069d254)[f.inner * 0x4e] *
               *(int *)(&DAT_0069ed00 + f.tyre * 0xe78)) / 100;
          f.value2 = *(int *)(&DAT_0069d256 + f.inner * 0x4e);
        }
        else if (f.tyre < 0xd) {
          f.value = *(int *)(&DAT_0069d248 + f.inner * 0x4e);
          *(uint *)(&DAT_0069d25a + f.inner * 0x4e) =
               ((uint)(byte)(&DAT_0069d254)[f.inner * 0x4e] *
               *(int *)(&DAT_0069ed00 + f.tyre * 0xe78)) / 100;
          f.value2 = *(int *)(&DAT_0069d25a + f.inner * 0x4e);
        }
      default:
        break;
      }
      if (f.value < f.min1) {
        f.min1 = f.value;
      }
      if (f.max1 < f.value) {
        f.max1 = f.value;
      }
      if (f.value2 < f.min2) {
        f.min2 = f.value2;
      }
      _asm mov eax, dword ptr [ebp - 0x18]
      _asm cmp dword ptr [ebp - 0x28], eax
      _asm jge MAX2_DONE
      _asm mov eax, dword ptr [ebp - 0x18]
      _asm mov dword ptr [ebp - 0x28], eax
MAX2_DONE:
      ;
    }
    (&DAT_006b7430)[f.out] = f.min1;
    f.out++;
    (&DAT_006b7430)[f.out] = f.max1;
    f.out++;
    (&DAT_006b7430)[f.out] = f.max1 - f.min1;
    f.out++;
    (&DAT_006b7430)[f.out] = f.min2;
    f.out++;
    (&DAT_006b7430)[f.out] = f.max2;
    f.out++;
    (&DAT_006b7430)[f.out] = f.max2 - f.min2;
    f.out++;
  }
}
