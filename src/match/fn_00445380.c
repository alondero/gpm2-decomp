// MATCH: exact
// Oracle function at virtual address 0x00445380. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006b4710;
extern unsigned char DAT_006b472c;

void FUN_00445380(int param_1)

{
  struct frame {
    int local_e4;
    undefined2 local_e0 [110];
  } f;
  
  f.local_e4 = 0;
  f.local_e0[0] = 0x1ea;
  f.local_e0[1] = 0x98;
  f.local_e0[2] = 0x235;
  f.local_e0[3] = 0x1e;
  f.local_e0[4] = 0x235;
  f.local_e0[5] = 0x14f;
  f.local_e0[6] = 0x235;
  f.local_e0[7] = 0x98;
  f.local_e0[8] = 0x1ea;
  f.local_e0[9] = 0x5b;
  f.local_e0[10] = 0x1ea;
  f.local_e0[0xb] = 0x14f;
  f.local_e0[0xc] = 0x235;
  f.local_e0[0xd] = 0xd5;
  f.local_e0[0xe] = 0x235;
  f.local_e0[0xf] = 0x5b;
  f.local_e0[0x10] = 0x235;
  f.local_e0[0x11] = 0x112;
  f.local_e0[0x12] = 0x235;
  f.local_e0[0x13] = 0x18c;
  f.local_e0[0x14] = 0x1ea;
  f.local_e0[0x15] = 0x18c;
  f.local_e0[0x16] = 0xc4;
  f.local_e0[0x17] = 100;
  f.local_e0[0x18] = 10;
  f.local_e0[0x19] = 0x2d;
  f.local_e0[0x1a] = 0x1db;
  f.local_e0[0x1b] = 0x2d;
  f.local_e0[0x1c] = 0xc4;
  f.local_e0[0x1d] = 0x2d;
  f.local_e0[0x1e] = 0x67;
  f.local_e0[0x1f] = 0x2d;
  f.local_e0[0x20] = 0x1db;
  f.local_e0[0x21] = 100;
  f.local_e0[0x22] = 0x121;
  f.local_e0[0x23] = 0x2d;
  f.local_e0[0x24] = 0x67;
  f.local_e0[0x25] = 100;
  f.local_e0[0x26] = 0x17e;
  f.local_e0[0x27] = 0x2d;
  f.local_e0[0x28] = 0x238;
  f.local_e0[0x29] = 0x2d;
  f.local_e0[0x2a] = 0x238;
  f.local_e0[0x2b] = 100;
  f.local_e0[0x2c] = 0x23a;
  f.local_e0[0x2d] = 0x136;
  f.local_e0[0x2e] = 500;
  f.local_e0[0x2f] = 0x136;
  f.local_e0[0x30] = 0x122;
  f.local_e0[0x31] = 0x19a;
  f.local_e0[0x32] = 500;
  f.local_e0[0x33] = 0x168;
  f.local_e0[0x34] = 0x1ae;
  f.local_e0[0x35] = 0x168;
  f.local_e0[0x36] = 0x168;
  f.local_e0[0x37] = 0x19a;
  f.local_e0[0x38] = 0x23a;
  f.local_e0[0x39] = 0x168;
  f.local_e0[0x3a] = 0x1ae;
  f.local_e0[0x3b] = 0x19a;
  f.local_e0[0x3c] = 0x23a;
  f.local_e0[0x3d] = 0x19a;
  f.local_e0[0x3e] = 500;
  f.local_e0[0x3f] = 0x19a;
  f.local_e0[0x40] = 0x23a;
  f.local_e0[0x41] = 0x104;
  f.local_e0[0x42] = 500;
  f.local_e0[0x43] = 0x5a;
  f.local_e0[0x44] = 500;
  f.local_e0[0x45] = 0xf0;
  f.local_e0[0x46] = 0x23a;
  f.local_e0[0x47] = 0x8c;
  f.local_e0[0x48] = 0x23a;
  f.local_e0[0x49] = 0x5a;
  f.local_e0[0x4a] = 500;
  f.local_e0[0x4b] = 0xbe;
  f.local_e0[0x4c] = 500;
  f.local_e0[0x4d] = 0x8c;
  f.local_e0[0x4e] = 0x23a;
  f.local_e0[0x4f] = 0x28;
  f.local_e0[0x50] = 0x23a;
  f.local_e0[0x51] = 0xbe;
  f.local_e0[0x52] = 500;
  f.local_e0[0x53] = 0x28;
  f.local_e0[0x54] = 0x23a;
  f.local_e0[0x55] = 0xf0;
  f.local_e0[0x56] = 0x23a;
  f.local_e0[0x57] = 0x122;
  f.local_e0[0x58] = 0x1ae;
  f.local_e0[0x59] = 0x19a;
  f.local_e0[0x5a] = 500;
  f.local_e0[0x5b] = 0x168;
  f.local_e0[0x5c] = 0x23a;
  f.local_e0[0x5d] = 0x136;
  f.local_e0[0x5e] = 0x23a;
  f.local_e0[0x5f] = 0x168;
  f.local_e0[0x60] = 0x1f9;
  f.local_e0[0x61] = 0x32;
  f.local_e0[0x62] = 7;
  f.local_e0[99] = 0xb4;
  f.local_e0[100] = 500;
  f.local_e0[0x65] = 0x19a;
  f.local_e0[0x66] = 0x23a;
  f.local_e0[0x67] = 0x32;
  f.local_e0[0x68] = 0x23a;
  f.local_e0[0x69] = 0x19a;
  f.local_e0[0x6a] = 7;
  f.local_e0[0x6b] = 0xe6;
  f.local_e0[0x6c] = 7;
  f.local_e0[0x6d] = 0x82;
  for (; f.local_e4 < 0xb; f.local_e4 = f.local_e4 + 1) {
    *(undefined2 *)(&DAT_006b4710 + f.local_e4 * 2) = *(undefined2 *)((int)f.local_e0 + param_1 * 0x2c + f.local_e4 * 4);
    *(undefined2 *)(&DAT_006b472c + f.local_e4 * 2) = *(undefined2 *)((int)f.local_e0 + param_1 * 0x2c + f.local_e4 * 4 + 2);
  }
}
