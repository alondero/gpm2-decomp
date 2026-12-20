// MATCH: partial (masked 95.3%, 20 differ)
// Oracle function at virtual address 0x005210b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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
extern char DAT_00647460;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0066dc44;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned char DAT_0071c318;
extern char s___2d__0071c310[];
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
undefined * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int FUN_00521d40(undefined4 param_1,char *param_2);
int sprintf();

void FUN_005210b0(void)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
    char *slot4;
    char *slot5;
    char *slot6;
    char *slot7;
    char *slot8;
    char *slot9;
    char *slot10;
  } s;
  undefined4 uVar1;
  int local_dc;
  int local_b0;
  int local_ac;
  int local_a4;
  char local_a0 [152];
  undefined4 local_8;
  
  local_ac = 0;
  local_8 = 0;
  FUN_0040bd30(0x68);
  DAT_006dd4f8 = 10;
  LoadStringA(DAT_006f7348,0x23ae,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_00403d00(s.slot0,0x13e,0x3f,9);
  DAT_006dd4f8 = 0xe0;
  LoadStringA(DAT_006f7348,0x23ae,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_00403d00(s.slot1,0x140,0x3d,9);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,7,0x88,0);
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_004039a0(s.slot3,0x145,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_004039a0(s.slot4,0x8e,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  s.slot5 = &DAT_006dace0;
  FUN_004039a0(s.slot5,0x1cc,0x88,0);
  LoadStringA(DAT_006f7348,0x22f9,&DAT_006dace0,0xff);
  s.slot6 = &DAT_006dace0;
  FUN_004039a0(s.slot6,0xe4,0x88,0);
  LoadStringA(DAT_006f7348,0x22f9,&DAT_006dace0,0xff);
  s.slot7 = &DAT_006dace0;
  FUN_004039a0(s.slot7,0x223,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  s.slot8 = &DAT_006dace0;
  FUN_004039a0(s.slot8,0x125,0x88,0);
  LoadStringA(DAT_006f7348,0x1b9c,&DAT_006dace0,0xff);
  s.slot9 = &DAT_006dace0;
  FUN_004039a0(s.slot9,0x263,0x88,0);
  for (; local_ac < 0x1a; local_ac = local_ac + 1) {
    if ((&DAT_0066dc42)[local_ac * 7] != -1) {
      if (local_ac >= 0xd) {
        local_a4 = 0x145;
      }
      else {
        local_a4 = 7;
      }
      if (local_ac >= 0xd) {
        local_dc = (local_ac + -0xd) * 0x10;
      }
      else {
        local_dc = local_ac << 4;
      }
      local_dc = local_dc + 0x98;
      for (local_b0 = 0;
           (local_b0 < 0x27 &&
            (*(short *)(local_b0 * 0x606 + 0x22 + DAT_00638ba8) != (&DAT_0066dc40)[local_ac * 7]));
           local_b0 = local_b0 + 1) {
      }
      if (local_b0 < 0x27) {
        if ((*(short *)(local_b0 * 0x606 + 6 + DAT_00638ba8) == 0x82) ||
           ((&DAT_00647460)[local_b0] != '\0')) {
          DAT_006dd4f8 = 100;
        }
        else {
          DAT_006dd4f8 = 0xb;
        }
        if ((&DAT_0069eb3b)[*(short *)(local_b0 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
          DAT_006dd4f8 = 0xdc;
        }
        sprintf(local_a0,s___2d__0071c310,local_ac + 1);
        FUN_004039a0(local_a0,local_a4,local_dc,0);
        FUN_004039a0(FUN_004087b0((int)(short)(&DAT_0066dc40)[local_ac * 7]),local_a4 + 0x16,local_dc,0);
        FUN_004039a0(&DAT_0069e0f0 +
                     (uint)(byte)(&DAT_0069eb30)[(short)(&DAT_0066dc42)[local_ac * 7] * 0xe78] *
                     0x14,local_a4 + 0x87,local_dc,0);
        if ((*(short *)(local_b0 * 0x606 + 6 + DAT_00638ba8) == 0x82) ||
           ((&DAT_00647460)[local_b0] != '\0')) {
          FUN_00521d40((int)(char)(&DAT_00647460)[local_b0],local_a0);
        }
        else {
          LoadStringA(DAT_006f7348,0x2333,&DAT_006dace0,0xff);
          s.slot10 = &DAT_006dace0;
          sprintf(local_a0,s.slot10);
        }
        FUN_004039a0(local_a0,local_a4 + 0xdf,local_dc,0);
        sprintf(local_a0,&DAT_0071c318,(int)(short)(&DAT_0066dc44)[local_ac * 7]);
        FUN_004039a0(local_a0,(local_a4 + 0x12e) - FUN_00407d40(local_a0,0,local_dc,0));
      }
    }
  }
}
