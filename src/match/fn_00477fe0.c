// MATCH: partial (masked 85.6%, 63 differ)
// Oracle function at virtual address 0x00477fe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069eea0;
extern char DAT_0069eeb8;
extern char DAT_0069eed0;
extern char DAT_0069f050;
extern char DAT_0069f05a;
extern char DAT_0069f0c6;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern char DAT_00715fa8;
extern char DAT_00715fbc;
extern unsigned char *PTR_s_xxxxx_00715fd0;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004555d0(int param_1,int param_2,int param_3,int param_4,int param_5);

void FUN_00477fe0(void)

{
  undefined1 local_pad[4];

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
    char *slot11;
  } s;
  int iVar1;
  uint uVar2;
  int local_28;
  uint local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_8;
  
  local_1c = 0x6b;
  FUN_0040bd30(0x62);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x17ed,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  iVar1 = FUN_004039a0(s.slot0,0x28,0x32,4) + 10;
  LoadStringA(DAT_006f7348,0x3afd,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_004039a0(s.slot1,iVar1,0x32,6);
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x26c6,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,0xad,0x56,0);
  LoadStringA(DAT_006f7348,0x26c7,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_004039a0(s.slot3,0x10e,0x56,0);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x26be,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_004039a0(s.slot4,0x28,0x46,0);
  for (local_28 = 0; local_28 < 9; local_28 = local_28 + 1) {
    uVar2 = (byte)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + local_28] / 10;
    if (uVar2 == 0) {
      DAT_006dd4f8 = 0xb;
      if (((*(short *)(&DAT_0069eea0 + DAT_006dc7e0 * 0xe78 + local_28 * 2) == 0) &&
          (*(short *)(&DAT_0069eeb8 + DAT_006dc7e0 * 0xe78 + local_28 * 2) == 0)) &&
         (*(short *)(&DAT_0069eed0 + DAT_006dc7e0 * 0xe78 + local_28 * 2) == 0)) {
        LoadStringA(DAT_006f7348,0x26cc,&DAT_006dace0,0xff);
        s.slot5 = &DAT_006dace0;
        FUN_004039a0(s.slot5,0xae,local_1c + 2,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x3b67,&DAT_006dace0,0xff);
        s.slot6 = &DAT_006dace0;
        FUN_004039a0(s.slot6,0xae,local_1c + -3,0);
      }
    }
    else if (uVar2 < 6) {
      FUN_004039a0(*(undefined4 *)(&DAT_00715fbc + uVar2 * 4),0xae,local_1c,0);
    }
    else {
      FUN_004039a0(PTR_s_xxxxx_00715fd0,0xae,local_1c,0);
      FUN_004039a0(*(undefined4 *)(&DAT_00715fa8 + uVar2 * 4),0xae,local_1c + 0xe,0);
    }
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
      local_18 = local_8 * 0x67 + 0x109;
      if (*(uint *)(&DAT_0069f0c6 + local_8 * 4 + local_28 * 0xc + DAT_006dc7e0 * 0xe78) == 0) {
        local_24 = 0;
      }
      else {
        local_24 = (uint)(*(int *)(&DAT_0069f05a +
                                  local_8 * 4 + local_28 * 0xc + DAT_006dc7e0 * 0xe78) * 100) /
                   *(uint *)(&DAT_0069f0c6 + local_8 * 4 + local_28 * 0xc + DAT_006dc7e0 * 0xe78);
      }
      if (local_24 >= 100) {
        local_24 = 100;
      }
      if (local_8 == 0) {
        DAT_006dd4f8 = 0xb;
        if (local_24 == 0) {
          LoadStringA(DAT_006f7348,0x26c8,&DAT_006dace0,0xff);
          s.slot7 = &DAT_006dace0;
          FUN_004039a0(s.slot7,0x10b,local_1c + 2,0);
        }
        else if (local_24 == 0) {
          LoadStringA(DAT_006f7348,0x26c9,&DAT_006dace0,0xff);
          s.slot8 = &DAT_006dace0;
          FUN_004039a0(s.slot8,0x10b,local_1c + 2,0);
        }
        else {
          local_24 = local_24 / 10;
        }
      }
      else {
        local_24 = local_24 / 10;
      }
      for (local_20 = 0; local_20 < (int)local_24 / 2; local_20 = local_20 + 1) {
        FUN_004091c0(local_8 + 1,local_18,local_1c,0x14,0x14,DAT_006e8ed0);
        local_18 = local_18 + 0x14;
      }
      if ((local_24 & 1) != 0) {
        FUN_004091c0(local_8 + 4,local_18,local_1c,0x14,0x14,DAT_006e8ed0);
      }
    }
    local_1c = local_1c + 0x20;
  }
  FUN_004555d0(0,0xc3,0x1ab,0,0);
  FUN_004555d0(2,0x13b,0x1ab,0,0);
  FUN_004555d0(1,0x1b3,0x1ab,0,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x1c53,&DAT_006dace0,0xff);
  s.slot9 = &DAT_006dace0;
  FUN_004039a0(s.slot9,0xc3,0x19b,0);
  LoadStringA(DAT_006f7348,0x1c55,&DAT_006dace0,0xff);
  s.slot10 = &DAT_006dace0;
  FUN_004039a0(s.slot10,0x13b,0x19b,0);
  LoadStringA(DAT_006f7348,0x1c54,&DAT_006dace0,0xff);
  s.slot11 = &DAT_006dace0;
  FUN_004039a0(s.slot11,0x1b3,0x19b,0);
}
