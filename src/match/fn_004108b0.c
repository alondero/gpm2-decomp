// MATCH: exact
// Oracle function at virtual address 0x004108b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069f61a;
extern char DAT_0069f61b;
extern unsigned char DAT_006adb1e;
int FUN_004111c0(int param_1,int param_2);

uint FUN_004108b0(int param_1)

{
  int local_c4;
  int local_c8;
  unsigned int local_c0;
  int local_bc [46];
  
  local_c8 = 0;
  local_bc[0] = 1;
  local_bc[1] = 2;
  local_bc[2] = 4;
  local_bc[3] = 8;
  local_bc[4] = 10;
  local_bc[5] = 0xf;
  local_bc[6] = 0x14;
  local_bc[7] = 0x1e;
  local_bc[8] = 0x28;
  local_bc[9] = 0x32;
  local_bc[10] = 0x46;
  local_bc[0xb] = 100;
  local_bc[0xc] = 0x7d;
  local_bc[0xd] = 0xaa;
  local_bc[0xe] = 200;
  local_bc[0xf] = 0xfa;
  local_bc[0x10] = 300;
  local_bc[0x11] = 400;
  local_bc[0x12] = 500;
  local_bc[0x13] = 0x28a;
  local_bc[0x14] = 900;
  local_bc[0x15] = 0x4e2;
  local_bc[0x16] = 0x5dc;
  local_bc[0x17] = 0x6d6;
  local_bc[0x18] = 2000;
  local_bc[0x19] = 0x8ca;
  local_bc[0x1a] = 0x9c4;
  local_bc[0x1b] = 0xabe;
  local_bc[0x1c] = 3000;
  local_bc[0x1d] = 0xcb2;
  local_bc[0x1e] = 0xdac;
  local_bc[0x1f] = 0xea6;
  local_bc[0x20] = 4000;
  local_bc[0x21] = 0x1194;
  local_bc[0x22] = 5000;
  local_bc[0x23] = 6000;
  local_bc[0x24] = 7000;
  local_bc[0x25] = 8000;
  local_bc[0x26] = 9000;
  local_bc[0x27] = 10000;
  local_bc[0x28] = 12000;
  local_bc[0x29] = 14000;
  local_bc[0x2a] = 16000;
  local_bc[0x2b] = 18000;
  local_bc[0x2c] = 20000;
  local_bc[0x2d] = 25000;
  for (local_c4 = 0; local_c8 <= (int)(uint)DAT_006adb1e; local_c8 = 1 + local_c8) {
    local_c4 = local_c4 + FUN_004111c0(param_1,local_c8);
  }
  local_c0 = (uint)(byte)(&DAT_0069f61a)[param_1 * 0xe78];
  while (local_bc[local_c0] < local_c4) {
    local_c0 = local_c0 + 1;
    if (local_c0 >= 0x2e) break;
  }
  if ((int)(uint)(byte)(&DAT_0069f61a)[param_1 * 0xe78] < (int)local_c0) {
    (&DAT_0069f61a)[param_1 * 0xe78] = (undefined1)local_c0;
    (&DAT_0069f61b)[param_1 * 0xe78]++;

    if (9 <= (byte)(&DAT_0069f61b)[param_1 * 0xe78]) {
      (&DAT_0069f61b)[param_1 * 0xe78] = 9;
    }
  }
  return ZEXT14((&DAT_0069f61b)[param_1 * 0xe78]);
}
