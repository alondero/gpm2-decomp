// MATCH: exact
// Oracle function at virtual address 0x004cce10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069d27c;
extern unsigned int DAT_0069dc04;
extern unsigned int DAT_0069dc08;
extern unsigned char DAT_0069dc14;
extern unsigned int DAT_0069dc16;
extern unsigned int DAT_0069dc1a;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern unsigned int DAT_006ace64;
extern unsigned int DAT_006ace68;
extern unsigned int DAT_006ace74;
extern unsigned int DAT_006ace78;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned int DAT_006adad4;
extern unsigned int DAT_006adad8;
extern unsigned int DAT_006adae4;
extern unsigned int DAT_006adae8;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
extern unsigned int DAT_006b46b4;
extern unsigned int DAT_006b46b8;
extern unsigned int DAT_006b46c4;
extern unsigned int DAT_006b46c8;

void FUN_004cce10(undefined1 param_1,undefined4 param_2,int param_3)

{
  switch(param_2) {
  case 4:
    (&DAT_006b3d32)[param_3 * 0x4c] = (&DAT_006b3d31)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006b3d34 + param_3 * 0x4c) = DAT_006b46b4;
    *(undefined4 *)(&DAT_006b3d44 + param_3 * 0x4c) = DAT_006b46c4;
    *(undefined4 *)(&DAT_006b3d48 + param_3 * 0x4c) = DAT_006b46c8;
    *(undefined4 *)(&DAT_006b3d38 + param_3 * 0x4c) = DAT_006b46b8;
    (&DAT_006b3d3c)[param_3 * 0x4c] = (&DAT_006b3d38)[param_3 * 0x4c];
    (&DAT_006b3d31)[param_3 * 0x4c] = param_1;
    (&DAT_006b3d6a)[param_3 * 0x4c] = 0;
    break;
  case 5:
    (&DAT_006ac4e2)[param_3 * 0x4c] = (&DAT_006ac4e1)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006ac4e4 + param_3 * 0x4c) = DAT_006ace64;
    *(undefined4 *)(&DAT_006ac4f4 + param_3 * 0x4c) = DAT_006ace74;
    *(undefined4 *)(&DAT_006ac4f8 + param_3 * 0x4c) = DAT_006ace78;
    *(undefined4 *)(&DAT_006ac4e8 + param_3 * 0x4c) = DAT_006ace68;
    (&DAT_006ac4ec)[param_3 * 0x4c] = (&DAT_006ac4e8)[param_3 * 0x4c];
    (&DAT_006ac4e1)[param_3 * 0x4c] = param_1;
    (&DAT_006ac51a)[param_3 * 0x4c] = 0;
    break;
  case 6:
    (&DAT_006ad152)[param_3 * 0x4c] = (&DAT_006ad151)[param_3 * 0x4c];
    *(undefined4 *)(&DAT_006ad154 + param_3 * 0x4c) = DAT_006adad4;
    *(undefined4 *)(&DAT_006ad164 + param_3 * 0x4c) = DAT_006adae4;
    *(undefined4 *)(&DAT_006ad168 + param_3 * 0x4c) = DAT_006adae8;
    *(undefined4 *)(&DAT_006ad158 + param_3 * 0x4c) = DAT_006adad8;
    (&DAT_006ad15c)[param_3 * 0x4c] = (&DAT_006ad158)[param_3 * 0x4c];
    (&DAT_006ad151)[param_3 * 0x4c] = param_1;
    (&DAT_006ad18a)[param_3 * 0x4c] = 0;
    break;
  case 7:
    (&DAT_0069d242)[param_3 * 0x4e] = (&DAT_0069d241)[param_3 * 0x4e];
    *(undefined4 *)(&DAT_0069d244 + param_3 * 0x4e) = DAT_0069dc04;
    (&DAT_0069d254)[param_3 * 0x4e] = DAT_0069dc14;
    *(undefined4 *)(&DAT_0069d256 + param_3 * 0x4e) = DAT_0069dc16;
    *(undefined4 *)(&DAT_0069d25a + param_3 * 0x4e) = DAT_0069dc1a;
    *(undefined4 *)(&DAT_0069d248 + param_3 * 0x4e) = DAT_0069dc08;
    (&DAT_0069d24c)[param_3 * 0x4e] = (&DAT_0069d248)[param_3 * 0x4e];
    (&DAT_0069d241)[param_3 * 0x4e] = param_1;
    (&DAT_0069d27c)[param_3 * 0x4e] = 0;
    break;
  }
}
