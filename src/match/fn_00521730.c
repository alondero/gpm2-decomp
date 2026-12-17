// MATCH: partial (masked 85.1%, 46 differ)
// Oracle function at virtual address 0x00521730. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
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

extern int DAT_00638ba8;
extern char DAT_00647460;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066d252;
extern short DAT_0066d26a;
int rand();

void FUN_00521730(void)

{
  int iVar1;
  int local_1f4;
  int local_1f0;
  int local_1ec;
  int local_1e4 [39];
  int local_148;
  int aiStack_144 [39];
  int local_a8;
  int local_a4;
  int local_a0 [39];
  
  local_148 = 0;
  local_a4 = 0;
  for (local_1ec = 0; local_1ec < 0x27; local_1ec = local_1ec + 1) {
    local_1e4[local_1ec] = local_1ec;
    if (*(byte *)(local_1ec * 0x606 + 0x514 + DAT_00638ba8) < 8) {
      local_148 = local_148 + 1;
      aiStack_144[local_1ec] =
           *(short *)(&DAT_00651258 + local_1ec * 0xe) * 6000 +
           *(short *)(&DAT_0065125a + local_1ec * 0xe) * 100 +
           *(short *)(&DAT_00651256 + local_1ec * 0xe) * 360000 +
           (int)*(short *)(&DAT_0065125c + local_1ec * 0xe) / 100;
      local_a0[local_1ec] = (int)*(short *)(&DAT_00651254 + local_1ec * 0xe);
      if ((*(short *)(local_1ec * 0x606 + 6 + DAT_00638ba8) == 0x82) &&
         (DAT_0066d252 <= *(short *)(&DAT_00651254 + local_1ec * 0xe))) {
        local_a0[local_1ec] = local_a0[local_1ec] + -1;
      }
      if (*(short *)(local_1ec * 0x606 + 6 + DAT_00638ba8) == 0x87) {
        local_a0[local_1ec] = local_a0[local_1ec] + 10;
      }
    }
    else {
      aiStack_144[local_1ec] = -3;
      local_a0[local_1ec] = -3;
    }
  }
  do {
    for (local_1ec = 0; local_1ec < 0x26; local_1ec = local_1ec + 1) {
      for (local_1f4 = 0; local_1f4 < 0x26; local_1f4 = local_1f4 + 1) {
        if (local_a0[local_1f4] < local_a0[local_1f4 + 1]) {
          iVar1 = aiStack_144[local_1f4 + 1];
          aiStack_144[local_1f4 + 1] = aiStack_144[local_1f4];
          aiStack_144[local_1f4] = iVar1;
          iVar1 = local_a0[local_1f4 + 1];
          local_a0[local_1f4 + 1] = local_a0[local_1f4];
          local_a0[local_1f4] = iVar1;
          local_a8 = local_1e4[local_1f4 + 1];
          local_1e4[local_1f4 + 1] = local_1e4[local_1f4];
          local_1e4[local_1f4] = local_a8;
        }
        else if ((local_a0[local_1f4 + 1] == local_a0[local_1f4]) &&
                (aiStack_144[local_1f4 + 1] < aiStack_144[local_1f4])) {
          iVar1 = aiStack_144[local_1f4 + 1];
          aiStack_144[local_1f4 + 1] = aiStack_144[local_1f4];
          aiStack_144[local_1f4] = iVar1;
          iVar1 = local_a0[local_1f4 + 1];
          local_a0[local_1f4 + 1] = local_a0[local_1f4];
          local_a0[local_1f4] = iVar1;
          local_a8 = local_1e4[local_1f4 + 1];
          local_1e4[local_1f4 + 1] = local_1e4[local_1f4];
          local_1e4[local_1f4] = local_a8;
        }
      }
    }
    if (local_a0[0] <= local_a0[1] + 4) break;
    local_a0[0] = local_a0[1] + -2;
    *(short *)(&DAT_00651254 + local_1e4[0] * 0xe) = (short)(local_a0[1] + -2);
    local_a4 = local_a4 + 1;
  } while (local_a4 < 3);
  for (local_1f4 = 0; local_1f4 < 0x27; local_1f4 = local_1f4 + 1) {
    *(short *)(local_1e4[local_1f4] * 0x606 + 0xc + DAT_00638ba8) = (short)local_1f4;
  }
  for (local_1f0 = 0; local_1f0 < DAT_0066d26a; local_1f0 = local_1f0 + 1) {
    if ((*(short *)(local_1f0 * 0x606 + 6 + DAT_00638ba8) == 0x96) &&
       ((int)*(short *)(&DAT_00651254 + local_1f0 * 0xe) < DAT_0066d252 + -4)) {
      iVar1 = rand();
      (&DAT_00647460)[local_1f0] = (char)((iVar1 << 4) / 0x7fff);
      if (((&DAT_00647460)[local_1f0] == '\0') ||
         ((((&DAT_00647460)[local_1f0] == '\r' || ((&DAT_00647460)[local_1f0] == '\x0e')) ||
          ((&DAT_00647460)[local_1f0] == 'G')))) {
        (&DAT_00647460)[local_1f0] = 10;
      }
      *(undefined2 *)(local_1f0 * 0x606 + 6 + DAT_00638ba8) = 0x82;
    }
  }
}
