// MATCH: partial
// Oracle function at virtual address 0x0042b670. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef rand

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

extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb40;
extern unsigned char DAT_006adb4c;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_006adb5c;
extern unsigned char DAT_006adb7f;
extern unsigned char DAT_006adb88;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006adbd7;
extern unsigned char DAT_006af7b5;
int memset();
int rand();

void FUN_0042b670(void)

{
  int iVar1;
  int local_180;
  uint local_17c;
  int local_178 [13];
  undefined1 local_144 [96];
  int local_e4 [56];
  
  local_e4[0xc] = 0x19;
  local_e4[0xd] = 0x18;
  local_e4[0xe] = 0x15;
  local_e4[0xf] = 0x2d;
  local_e4[0x10] = 0x25;
  local_e4[0x11] = 0x29;
  local_e4[0x12] = 0x13;
  local_e4[0x13] = 10;
  local_e4[0x14] = 0xe;
  local_e4[0x15] = 0xf;
  local_e4[0x16] = 0x10;
  local_e4[0x17] = 0x12;
  local_e4[0x18] = 0x23;
  local_e4[0x19] = 0x24;
  local_e4[0] = 0x2b;
  local_e4[1] = 0x4b;
  local_e4[2] = 0x3b;
  local_e4[3] = 0x43;
  local_e4[4] = 0x3d;
  local_e4[5] = 0x49;
  local_e4[6] = 0x32;
  local_e4[7] = 0x36;
  local_e4[8] = 0x33;
  local_e4[9] = 0x37;
  local_e4[10] = 0x3c;
  local_e4[0xb] = 0x44;
  local_178[0] = 0x1e;
  local_178[1] = 0x1a;
  local_178[2] = 0x19;
  local_178[3] = 0x21;
  local_178[4] = 0x1d;
  local_178[5] = 0x20;
  local_178[6] = 0x1c;
  local_178[7] = 0x1e;
  local_178[8] = 0x1e;
  local_178[9] = 0x19;
  local_178[10] = 0x1b;
  local_178[0xb] = 0x19;
  local_e4[0x1a] = 0;
  local_e4[0x1b] = 1;
  local_e4[0x1c] = 2;
  local_e4[0x1d] = 2;
  local_e4[0x1e] = 3;
  local_e4[0x1f] = 4;
  local_e4[0x20] = 5;
  local_e4[0x21] = 6;
  local_e4[0x22] = 6;
  local_e4[0x23] = 7;
  local_e4[0x24] = 0xc;
  local_e4[0x25] = 9;
  local_e4[0x26] = 9;
  local_e4[0x27] = 10;
  local_e4[0x28] = 0xb;
  local_e4[0x29] = 0xc;
  local_e4[0x2a] = 0xd;
  local_e4[0x2b] = 0xd;
  local_e4[0x2c] = 0xe;
  local_e4[0x2d] = 0xf;
  local_e4[0x2e] = 0xf;
  local_e4[0x2f] = 0x10;
  local_e4[0x30] = 0x11;
  local_e4[0x31] = 0x12;
  local_e4[0x32] = 0x12;
  local_e4[0x33] = 4;
  local_e4[0x34] = 0x14;
  local_e4[0x35] = 9;
  local_e4[0x36] = 9;
  local_e4[0x37] = 9;
  memset(local_144,0,0x60);
  local_180 = 0;
  for (local_17c = 0x30; (int)local_17c < 0x4e; local_17c = local_17c + 1) {
    (&DAT_006adb20)[local_17c * 0xae] = (undefined1)local_17c;
    (&DAT_006adb21)[local_17c * 0xae] = 0xe;
    (&DAT_006adb88)[local_17c * 0xae] = (undefined1)local_17c;
    iVar1 = rand();
    (&DAT_006adb2a)[local_17c * 0xae] = (char)((iVar1 * 6) / 0x7fff) + '\x12';
    *(undefined4 *)(&DAT_006adb24 + local_17c * 0xae) = 10000;
    *(undefined4 *)(&DAT_006adb38 + local_17c * 0xae) = 500;
    *(undefined4 *)(&DAT_006adb3c + local_17c * 0xae) = 5000;
    (&DAT_006adb21)[local_17c * 0xae] = 0xe;
    (&DAT_006adb22)[local_17c * 0xae] = 2;
    (&DAT_006adb29)[local_17c * 0xae] = 0;
    (&DAT_006adb28)[local_17c * 0xae] = 0;
    (&DAT_006adb89)[local_17c * 0xae] = (char)local_e4[local_180 + 0x1a];
    (&DAT_006adb7f)[local_17c * 0xae] = 0xff;
    memset(&DAT_006adb5c + local_17c * 0xae,-1,0x11);
    local_180 = local_180 + 1;
  }
  for (local_17c = 0; (int)local_17c < 7; local_17c = local_17c + 1) {
    do {
      iVar1 = rand();
      local_178[0xc] = (iVar1 * 0x1e) / 0x7fff + 0x1e;
    } while ((&DAT_006adb50)[local_178[0xc] * 0xae] != '\0');
    iVar1 = rand();
    iVar1 = (iVar1 * 6) / 0x7fff;
    if (6 < iVar1) {
      iVar1 = 7;
    }
    if (iVar1 < 2) {
      iVar1 = 1;
    }
    (&DAT_006adb50)[local_178[0xc] * 0xae] = 1;
    *(int *)(&DAT_006adb4c + local_178[0xc] * 0xae) = iVar1 * 500000;
    *(undefined4 *)(&DAT_006adb38 + local_178[0xc] * 0xae) = 0;
    *(undefined4 *)(&DAT_006adb3c + local_178[0xc] * 0xae) = 0;
    *(undefined4 *)(&DAT_006adb24 + local_178[0xc] * 0xae) =
         *(undefined4 *)(&DAT_006adb4c + local_178[0xc] * 0xae);
  }
  for (local_17c = 0; local_17c < 0xe; local_17c = local_17c + 1) {
    (&DAT_006adb88)[local_e4[local_17c + 0xc] * 0xae] = 99;
    iVar1 = rand();
    (&DAT_006adb2a)[local_e4[local_17c + 0xc] * 0xae] = (char)((iVar1 * 5) / 0x7fff) + '\x12';
    for (local_180 = 0; local_180 < 0xc; local_180 = local_180 + 1) {
      iVar1 = rand();
      (&DAT_006adb2b)[local_180 + local_e4[local_17c + 0xc] * 0xae] = (char)((iVar1 * 2) / 0x7fff);
    }
    (&DAT_006adb34)[local_e4[local_17c + 0xc] * 0xae] = 0;
    *(undefined2 *)(&DAT_006adb40 + local_e4[local_17c + 0xc] * 0xae) = 0;
    (&DAT_006adb29)[local_e4[local_17c + 0xc] * 0xae] = 0;
    (&DAT_006adb28)[local_e4[local_17c + 0xc] * 0xae] = 0;
  }
  for (local_17c = 0; local_17c < 0xc; local_17c = local_17c + 1) {
    (&DAT_006adb2a)[local_e4[local_17c] * 0xae] = (char)local_178[local_17c];
    iVar1 = rand();
    (&DAT_006adb34)[local_e4[local_17c] * 0xae] = (char)((iVar1 * 3) / 0x7fff) + '\x01';
  }
  DAT_006adbd7 = 0;
  DAT_006af7b5 = 0;
}
