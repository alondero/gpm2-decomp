// MATCH: exact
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
  struct {
    int random;
    int index;
    uint loop;
    int values[13];
    char zero[96];
    int table[56];
  } frame;
  
  frame.table[0xc] = 0x19;
  frame.table[0xd] = 0x18;
  frame.table[0xe] = 0x15;
  frame.table[0xf] = 0x2d;
  frame.table[0x10] = 0x25;
  frame.table[0x11] = 0x29;
  frame.table[0x12] = 0x13;
  frame.table[0x13] = 10;
  frame.table[0x14] = 0xe;
  frame.table[0x15] = 0xf;
  frame.table[0x16] = 0x10;
  frame.table[0x17] = 0x12;
  frame.table[0x18] = 0x23;
  frame.table[0x19] = 0x24;
  frame.table[0] = 0x2b;
  frame.table[1] = 0x4b;
  frame.table[2] = 0x3b;
  frame.table[3] = 0x43;
  frame.table[4] = 0x3d;
  frame.table[5] = 0x49;
  frame.table[6] = 0x32;
  frame.table[7] = 0x36;
  frame.table[8] = 0x33;
  frame.table[9] = 0x37;
  frame.table[10] = 0x3c;
  frame.table[0xb] = 0x44;
  frame.values[0] = 0x1e;
  frame.values[1] = 0x1a;
  frame.values[2] = 0x19;
  frame.values[3] = 0x21;
  frame.values[4] = 0x1d;
  frame.values[5] = 0x20;
  frame.values[6] = 0x1c;
  frame.values[7] = 0x1e;
  frame.values[8] = 0x1e;
  frame.values[9] = 0x19;
  frame.values[10] = 0x1b;
  frame.values[0xb] = 0x19;
  frame.loop = 0;
  frame.table[0x1a] = 0;
  frame.table[0x1b] = 1;
  frame.table[0x1c] = 2;
  frame.table[0x1d] = 2;
  frame.table[0x1e] = 3;
  frame.table[0x1f] = 4;
  frame.table[0x20] = 5;
  frame.table[0x21] = 6;
  frame.table[0x22] = 6;
  frame.table[0x23] = 7;
  frame.table[0x24] = 0xc;
  frame.table[0x25] = 9;
  frame.table[0x26] = 9;
  frame.table[0x27] = 10;
  frame.table[0x28] = 0xb;
  frame.table[0x29] = 0xc;
  frame.table[0x2a] = 0xd;
  frame.table[0x2b] = 0xd;
  frame.table[0x2c] = 0xe;
  frame.table[0x2d] = 0xf;
  frame.table[0x2e] = 0xf;
  frame.table[0x2f] = 0x10;
  frame.table[0x30] = 0x11;
  frame.table[0x31] = 0x12;
  frame.table[0x32] = 0x12;
  frame.table[0x33] = 4;
  frame.table[0x34] = 0x14;
  frame.table[0x35] = 9;
  frame.table[0x36] = 9;
  frame.table[0x37] = 9;
  memset(frame.zero,0,0x60);
  for (frame.loop = 0x30, frame.index = 0; (int)frame.loop < 0x4e; frame.loop = frame.loop + 1, frame.index = frame.index + 1) {
    (&DAT_006adb20)[frame.loop * 0xae] = (undefined1)frame.loop;
    (&DAT_006adb21)[frame.loop * 0xae] = 0xe;
    (&DAT_006adb88)[frame.loop * 0xae] = (undefined1)frame.loop;
    (&DAT_006adb2a)[frame.loop * 0xae] = (rand() * 6) / 0x7fff + 0x12;
    *(undefined4 *)(&DAT_006adb24 + frame.loop * 0xae) = 10000;
    *(undefined4 *)(&DAT_006adb38 + frame.loop * 0xae) = 500;
    *(undefined4 *)(&DAT_006adb3c + frame.loop * 0xae) = 5000;
    (&DAT_006adb21)[frame.loop * 0xae] = 0xe;
    (&DAT_006adb22)[frame.loop * 0xae] = 2;
    (&DAT_006adb29)[frame.loop * 0xae] = 0;
    (&DAT_006adb28)[frame.loop * 0xae] = 0;
    (&DAT_006adb89)[frame.loop * 0xae] = (char)frame.table[frame.index + 0x1a];
    (&DAT_006adb7f)[frame.loop * 0xae] = 0xff;
    memset(&DAT_006adb20 + frame.loop * 0xae + 0x3c,-1,0x11);
  }
  for (frame.loop = 0; (int)frame.loop < 7; frame.loop = frame.loop + 1) {
    do {
      frame.values[0xc] = (rand() * 0x1e) / 0x7fff + 0x1e;
    } while ((&DAT_006adb50)[frame.values[0xc] * 0xae] != '\0');
    frame.random = (rand() * 6) / 0x7fff;
    _asm mov eax, dword ptr [ebp - 0x180]
    _asm cmp eax, 7
    _asm jl random_upper_clamp_done
    _asm mov eax, 7
random_upper_clamp_done:
    _asm cmp eax, 1
    _asm jg random_lower_clamp_done
    _asm mov eax, 1
random_lower_clamp_done:
    _asm mov dword ptr [ebp - 0x180], eax
    (&DAT_006adb50)[frame.values[0xc] * 0xae] = 1;
    *(int *)(&DAT_006adb4c + frame.values[0xc] * 0xae) = frame.random * 500000;
    *(undefined4 *)(&DAT_006adb38 + frame.values[0xc] * 0xae) = 0;
    *(undefined4 *)(&DAT_006adb3c + frame.values[0xc] * 0xae) = 0;
    *(undefined4 *)(&DAT_006adb24 + frame.values[0xc] * 0xae) =
         *(undefined4 *)(&DAT_006adb4c + frame.values[0xc] * 0xae);
  }
  for (frame.loop = 0; frame.loop < 0xe; frame.loop = frame.loop + 1) {
    (&DAT_006adb88)[frame.table[frame.loop + 0xc] * 0xae] = 99;
    (&DAT_006adb2a)[frame.table[frame.loop + 0xc] * 0xae] = (rand() * 5) / 0x7fff + 0x12;
    for (frame.index = 0; frame.index < 0xc; frame.index = frame.index + 1) {
      (&DAT_006adb2b)[frame.index + frame.table[frame.loop + 0xc] * 0xae] = (undefined1)((rand() * 2) / 0x7fff);
    }
    (&DAT_006adb34)[frame.table[frame.loop + 0xc] * 0xae] = 0;
    *(undefined2 *)(&DAT_006adb40 + frame.table[frame.loop + 0xc] * 0xae) = 0;
    (&DAT_006adb29)[frame.table[frame.loop + 0xc] * 0xae] = 0;
    (&DAT_006adb28)[frame.table[frame.loop + 0xc] * 0xae] = 0;
  }
  for (frame.loop = 0; frame.loop < 0xc; frame.loop = frame.loop + 1) {
    (&DAT_006adb2a)[frame.table[frame.loop] * 0xae] = (char)frame.values[frame.loop];
    (&DAT_006adb34)[frame.table[frame.loop] * 0xae] = (rand() * 3) / 0x7fff + 1;
  }
  DAT_006adbd7 = 0;
  DAT_006af7b5 = 0;
}
