// MATCH: partial (masked 90.9%, 63 differ)
// Oracle function at virtual address 0x00510680. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern unsigned char DAT_00645dda;
extern short DAT_0064745c;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066dc46;
extern short DAT_0066dc48;
extern short DAT_0066dc4a;
extern short DAT_0066dc4c;
extern int DAT_0067dbd0;
extern char DAT_0069cbb0;
int FUN_004a0930(int param_1,int param_2);
int FUN_00522da0(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);

void FUN_00510680(void)

{
  struct {
    uint uVar1;
    bool bVar2;
    int iVar3;
    int local_20c;
    int local_208;
    int local_204;
  } s;
  int aiStack_1f8 [39];
  int local_15c;
  int aiStack_158 [39];
  int local_bc;
  uint local_b8;
  int local_b4;
  uint local_b0;
  int local_ac;
  undefined4 local_a8;
  int aiStack_a4 [39];
  uint local_8;
  
    local_15c = 0;
  local_a8 = 0;
  local_15c = 0;
  for (s.local_204 = 0; s.local_204 < 0x27; s.local_204 = s.local_204 + 1) {
    aiStack_1f8[s.local_204] = s.local_204;
    if ((*(byte *)(s.local_204 * 0x606 + 0x514 + DAT_00638ba8) == '\x05') ||
       (*(byte *)(s.local_204 * 0x606 + 0x514 + DAT_00638ba8) == '\x19')) {
      s.bVar2 = true;
    }
    else {
      s.bVar2 = false;
    }
    if (s.bVar2) {
      local_15c = local_15c + 1;
      aiStack_158[s.local_204] =
           *(short *)(&DAT_00651258 + s.local_204 * 0xe) * 6000 +
           *(short *)(&DAT_0065125a + s.local_204 * 0xe) * 100 +
           *(short *)(&DAT_00651256 + s.local_204 * 0xe) * 360000 +
           (int)*(short *)(&DAT_0065125c + s.local_204 * 0xe) / 100;
      aiStack_a4[s.local_204] = (int)*(short *)(&DAT_00651254 + s.local_204 * 0xe);
    }
    else {
      aiStack_158[s.local_204] = -3;
      aiStack_a4[s.local_204] = -3;
    }
  }
  for (s.local_204 = 0; s.local_204 < 0x26; s.local_204 = s.local_204 + 1) {
    for (s.local_20c = 0; s.local_20c < 0x26; s.local_20c = s.local_20c + 1) {
      if (aiStack_a4[s.local_20c] < aiStack_a4[s.local_20c + 1]) {
        s.iVar3 = aiStack_158[s.local_20c + 1];
        aiStack_158[s.local_20c + 1] = aiStack_158[s.local_20c];
        aiStack_158[s.local_20c] = s.iVar3;
        local_b4 = aiStack_a4[s.local_20c + 1];
        aiStack_a4[s.local_20c + 1] = aiStack_a4[s.local_20c];
        aiStack_a4[s.local_20c] = local_b4;
        local_b4 = aiStack_1f8[s.local_20c + 1];
        aiStack_1f8[s.local_20c + 1] = aiStack_1f8[s.local_20c];
        aiStack_1f8[s.local_20c] = local_b4;
      }
      else if ((aiStack_a4[s.local_20c + 1] == aiStack_a4[s.local_20c]) &&
              (aiStack_158[s.local_20c + 1] < aiStack_158[s.local_20c])) {
        s.iVar3 = aiStack_158[s.local_20c + 1];
        aiStack_158[s.local_20c + 1] = aiStack_158[s.local_20c];
        aiStack_158[s.local_20c] = s.iVar3;
        local_b4 = aiStack_a4[s.local_20c + 1];
        aiStack_a4[s.local_20c + 1] = aiStack_a4[s.local_20c];
        aiStack_a4[s.local_20c] = local_b4;
        local_b4 = aiStack_1f8[s.local_20c + 1];
        aiStack_1f8[s.local_20c + 1] = aiStack_1f8[s.local_20c];
        aiStack_1f8[s.local_20c] = local_b4;
      }
    }
  }
  local_ac = *(short *)(&DAT_00651258 + (&DAT_0064745c)[0] * 0xe) * 6000 +
             *(short *)(&DAT_0065125a + DAT_0064745c * 0xe) * 100 +
             *(short *)(&DAT_00651256 + DAT_0064745c * 0xe) * 360000 +
             (int)*(short *)(&DAT_0065125c + DAT_0064745c * 0xe) / 100;
  DAT_00645dda = (byte)local_15c;
  for (s.local_208 = 0; s.local_208 < 0x27; s.local_208 = s.local_208 + 1) {
    *(undefined2 *)(s.local_208 * 0x606 + 0xc + DAT_00638ba8) = 0x1a;
  }
  for (s.local_208 = 0; s.local_208 < (int)(uint)DAT_00645dda; s.local_208 = s.local_208 + 1) {
    local_bc = aiStack_1f8[s.local_208];
    *(short *)(local_bc * 0x606 + 0xc + DAT_00638ba8) = (short)s.local_208;
    *(undefined2 *)(&DAT_00651250 + local_bc * 0xe) =
         *(undefined2 *)(local_bc * 0x606 + 0x22 + DAT_00638ba8);
    *(undefined2 *)(&DAT_00651252 + local_bc * 0xe) =
         *(undefined2 *)(local_bc * 0x606 + 0x24 + DAT_00638ba8);
    if ((*(short *)(&DAT_00651254 + DAT_0064745c * 0xe) + -1 <=
         (int)*(short *)(&DAT_00651254 + local_bc * 0xe)) && (s.local_208 != 0)) {
      s.iVar3 = FUN_004a0930(local_bc,(int)DAT_0064745c);
      s.uVar1 = (uint)(s.iVar3 * DAT_0067dbd0) >> 1;
      local_b8 = s.uVar1 % 36000;
      local_8 = local_b8 / 600;
      local_b8 = local_b8 % 600;
      *(undefined2 *)(&DAT_0065125c + local_bc * 0xe) =
           *(undefined2 *)(&DAT_0065125c + DAT_0064745c * 0xe);
      *(undefined2 *)(&DAT_0065125a + local_bc * 0xe) =
           *(undefined2 *)(&DAT_0065125a + DAT_0064745c * 0xe);
      *(undefined2 *)(&DAT_00651258 + local_bc * 0xe) =
           *(undefined2 *)(&DAT_00651258 + DAT_0064745c * 0xe);
      *(undefined2 *)(&DAT_00651256 + local_bc * 0xe) =
           *(undefined2 *)(&DAT_00651256 + DAT_0064745c * 0xe);
      *(short *)(&DAT_0065125c + local_bc * 0xe) =
           *(short *)(&DAT_0065125c + local_bc * 0xe) + local_b8;
      if (*(short *)(&DAT_0065125c + local_bc * 0xe) >= 1000) {
        *(short *)(&DAT_0065125c + local_bc * 0xe) =
             *(short *)(&DAT_0065125c + local_bc * 0xe) + -1000;
        (*(short *)(&DAT_0065125a + local_bc * 0xe))++;
      }
      *(short *)(&DAT_0065125a + local_bc * 0xe) =
           *(short *)(&DAT_0065125a + local_bc * 0xe) + local_8;
      if (*(short *)(&DAT_0065125a + local_bc * 0xe) >= 60) {
        *(short *)(&DAT_0065125a + local_bc * 0xe) =
             *(short *)(&DAT_0065125a + local_bc * 0xe) + -0x3c;
        (*(short *)(&DAT_00651258 + local_bc * 0xe))++;
      }
      *(short *)(&DAT_00651258 + local_bc * 0xe) =
           *(short *)(&DAT_00651258 + local_bc * 0xe) + (s.uVar1 / 36000);
      if (*(short *)(&DAT_00651258 + local_bc * 0xe) >= 60) {
        *(short *)(&DAT_00651258 + local_bc * 0xe) =
             *(short *)(&DAT_00651258 + local_bc * 0xe) + -0x3c;
        (*(short *)(&DAT_00651256 + local_bc * 0xe))++;
      }
      *(undefined2 *)(local_bc * 0x606 + 0x4ea + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00651256 + local_bc * 0xe);
      (&DAT_0066dc46)[s.local_208 * 7] = *(undefined2 *)(local_bc * 0x606 + 0x4ea + DAT_00638ba8);
      *(undefined2 *)(local_bc * 0x606 + 0x4ec + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00651258 + local_bc * 0xe);
      (&DAT_0066dc48)[s.local_208 * 7] = *(undefined2 *)(local_bc * 0x606 + 0x4ec + DAT_00638ba8);
      *(undefined2 *)(local_bc * 0x606 + 0x4ee + DAT_00638ba8) =
           *(undefined2 *)(&DAT_0065125a + local_bc * 0xe);
      (&DAT_0066dc4a)[s.local_208 * 7] = *(undefined2 *)(local_bc * 0x606 + 0x4ee + DAT_00638ba8);
      *(undefined2 *)(local_bc * 0x606 + 0x4f0 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_0065125c + local_bc * 0xe);
      (&DAT_0066dc4c)[s.local_208 * 7] = *(undefined2 *)(local_bc * 0x606 + 0x4f0 + DAT_00638ba8);
      local_b0 = local_b8;
    }
    FUN_00522da0(&DAT_0069cbb0,local_bc,(int)*(short *)(local_bc * 0x606 + 0x4ea + DAT_00638ba8),
                 (int)*(short *)(local_bc * 0x606 + 0x4ec + DAT_00638ba8),
                 (int)*(short *)(local_bc * 0x606 + 0x4ee + DAT_00638ba8),
                 (int)*(short *)(local_bc * 0x606 + 0x4f0 + DAT_00638ba8),
                 *(undefined1 *)(local_bc * 0x606 + 0x21 + DAT_00638ba8));
  }
}
