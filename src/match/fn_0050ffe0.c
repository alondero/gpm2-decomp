// MATCH: partial (masked 95.4%, 17 differ)
// Oracle function at virtual address 0x0050ffe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00651254;
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
extern unsigned char DAT_0069cbb0;
int FUN_00522ca0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);

void FUN_0050ffe0(void)

{
  int iVar1;
  int bVar2;
  int local_1f8;
  int local_1f4;
  int local_1ec;
  int local_1e8 [39];
  int aiStack_14c [39];
  int local_b0;
  int aiStack_a0 [39];
  
  local_1ec = 0;
  for (local_1f4 = 0; local_1f4 < 0x27; local_1f4 = local_1f4 + 1) {
    local_1e8[local_1f4] = local_1f4;
    if ((*(unsigned char *)(local_1f4 * 0x606 + 0x514 + DAT_00638ba8) == '\x05') ||
       (*(unsigned char *)(local_1f4 * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
      bVar2 = true;
    }
    else {
      bVar2 = false;
    }
    if (!bVar2) {
      aiStack_14c[local_1f4] = -3;
      aiStack_a0[local_1f4] = -3;
    }
    else {
      local_1ec = local_1ec + 1;
      aiStack_14c[local_1f4] =
           (*(short *)(&DAT_0065125a + local_1f4 * 0xe) * 100 +
            *(short *)(&DAT_00651256 + local_1f4 * 0xe) * 360000) +
           (int)*(short *)(&DAT_0065125c + local_1f4 * 0xe) / 100 +
           *(short *)(&DAT_00651258 + local_1f4 * 0xe) * 6000;
      aiStack_14c[local_1f4] =
           aiStack_14c[local_1f4] + *(short *)(local_1f4 * 0x606 + 0xc + DAT_00638ba8) * 20000;
      aiStack_a0[local_1f4] = (int)*(short *)(&DAT_00651254 + local_1f4 * 0xe);
    }
  }
  for (local_1f4 = 0; local_1f4 < 0x26; local_1f4 = local_1f4 + 1) {
    for (local_1f8 = 0; local_1f8 < 0x26; local_1f8 = local_1f8 + 1) {
      if (aiStack_a0[local_1f8] < aiStack_a0[local_1f8 + 1]) {
        iVar1 = aiStack_14c[local_1f8 + 1];
        aiStack_14c[local_1f8 + 1] = aiStack_14c[local_1f8];
        aiStack_14c[local_1f8] = iVar1;
        local_b0 = aiStack_a0[local_1f8 + 1];
        aiStack_a0[local_1f8 + 1] = aiStack_a0[local_1f8];
        aiStack_a0[local_1f8] = local_b0;
        local_b0 = local_1e8[local_1f8 + 1];
        local_1e8[local_1f8 + 1] = local_1e8[local_1f8];
        local_1e8[local_1f8] = local_b0;
      }
      else if ((aiStack_a0[local_1f8 + 1] == aiStack_a0[local_1f8]) &&
              (aiStack_14c[local_1f8 + 1] < aiStack_14c[local_1f8])) {
        iVar1 = aiStack_14c[local_1f8 + 1];
        aiStack_14c[local_1f8 + 1] = aiStack_14c[local_1f8];
        aiStack_14c[local_1f8] = iVar1;
        local_b0 = aiStack_a0[local_1f8 + 1];
        aiStack_a0[local_1f8 + 1] = aiStack_a0[local_1f8];
        aiStack_a0[local_1f8] = local_b0;
        local_b0 = local_1e8[local_1f8 + 1];
        local_1e8[local_1f8 + 1] = local_1e8[local_1f8];
        local_1e8[local_1f8] = local_b0;
      }
    }
  }
  local_b0 = local_1e8[0];
  *(undefined2 *)(local_1e8[0] * 0x606 + 0x4ea + DAT_00638ba8) = 2;
  *(undefined2 *)(local_1e8[0] * 0x606 + 0x4ec + DAT_00638ba8) = 0;
  *(undefined2 *)(local_1e8[0] * 0x606 + 0x4ee + DAT_00638ba8) = 0;
  *(undefined2 *)(local_1e8[0] * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
  for (local_1f4 = 0; local_1f4 < local_1ec; local_1f4 = local_1f4 + 1) {
    iVar1 = local_1e8[local_1f4];
    if ((local_1f4 != 0) &&
       (*(unsigned char *)(iVar1 * 0x606 + 0x21 + DAT_00638ba8) ==
        *(unsigned char *)(local_b0 * 0x606 + 0x21 + DAT_00638ba8))) {
      *(undefined2 *)(iVar1 * 0x606 + 0x4ea + DAT_00638ba8) = 2;
      *(undefined2 *)(iVar1 * 0x606 + 0x4ec + DAT_00638ba8) = 0;
      *(undefined2 *)(iVar1 * 0x606 + 0x4ee + DAT_00638ba8) = 0;
      *(undefined2 *)(iVar1 * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
    }
    FUN_00522ca0(&DAT_0069cbb0,iVar1,(int)*(short *)(iVar1 * 0x606 + 0x4ea + DAT_00638ba8),
                 (int)*(short *)(iVar1 * 0x606 + 0x4ec + DAT_00638ba8),
                 (int)*(short *)(iVar1 * 0x606 + 0x4ee + DAT_00638ba8),
                 (int)*(short *)(iVar1 * 0x606 + 0x4f0 + DAT_00638ba8),
                 *(undefined1 *)(iVar1 * 0x606 + 0x21 + DAT_00638ba8));
  }
}
