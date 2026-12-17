// MATCH: partial (masked 87.4%, 107 differ)
// Oracle function at virtual address 0x00488930. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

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

extern unsigned int DAT_0054df34;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645fe0;
extern unsigned short DAT_00645fe2;
extern unsigned short DAT_0064604a;
extern unsigned char DAT_00647460;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515b6;
extern unsigned char DAT_006515b8;
extern unsigned char DAT_006515d4;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_00661137;
extern unsigned short DAT_00661208;
extern unsigned short DAT_00662c78;
extern unsigned short DAT_0066d19a;
extern unsigned char DAT_0066d19c;
extern unsigned char DAT_0066d19d;
extern unsigned short DAT_0066d19e;
extern unsigned char DAT_0066d1c0;
extern unsigned short DAT_0066d262;
extern unsigned char DAT_0066d3b2;
extern unsigned short DAT_0066d3b4;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_00678a00;
extern unsigned char DAT_00678a02;
extern unsigned short DAT_0067d82c;
extern unsigned int DAT_0067dbd0;
extern unsigned char DAT_006811a6;
extern unsigned short DAT_0069d23c;
extern unsigned short DAT_006b1cb2;
extern unsigned char DAT_006b47f4;
extern unsigned short _DAT_00645dac;
extern unsigned short _DAT_00645fc8;
extern unsigned short _DAT_0064604c;
extern unsigned short _DAT_006514d0;
extern unsigned short _DAT_0066d3b0;
extern unsigned int _DAT_0066d40c;
extern char s_racepan_pcx_0071889c[];
undefined4 FUN_00411de0(LPCSTR param_1,int param_2,int param_3,int param_4,int param_5,uint param_6);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_00481270(int param_1);
undefined4 FUN_00489540(int param_1);
int FUN_00489770(void);
int FUN_00489800(void);
int FUN_00489940(int param_1);
undefined4 FUN_004a1b80(int param_1,int param_2);
int FUN_00516ca0(int param_1);
int FUN_00526e60(void);
int memset();


void FUN_00488930(int param_1)

{
  short sVar1;
  undefined4 uVar2;
  int local_18;
  uint local_14;
  undefined2 local_10;
  undefined2 uStack_e;
  
  FUN_00489800();
  DAT_00661208 = (undefined2)(((uint)DAT_0066d19a * 100) / (uint)(int)DAT_00678a00);
  (&DAT_0067dbd0)[0] = ((uint)(&DAT_0066d19c)[0] * 60000 + (uint)DAT_0066d19d * 1000 + 5000 + (uint)DAT_0066d19e
                 ) / (uint)(int)DAT_00678a00;
  for (local_14 = 0; (int)local_14 < 0x10; local_14 = local_14 + 1) {
    (&DAT_006515a0)[local_14] = 0;
  }
  _DAT_0066d40c = (uint)DAT_0066d19c * 6000 + (uint)DAT_0066d19d * 100 + DAT_0066d19e / 10;
  DAT_00645fe0 = 1;
  if ((DAT_0057b2ee == 0) || (DAT_0057b2e6 == 0)) {
    DAT_00645fe2 = 0;
  }
  else {
    DAT_00645fe2 = (short)DAT_0057b2e6 * 3;
  }
  _DAT_0064604c = 0;
  DAT_0067d82c = 0;
  DAT_0054df34 = 0;
  DAT_0066d3b2 = 0;
  DAT_00661137 = 0;
  FUN_00489770();
  if (DAT_0066dc37 != '\x05') {
    for (local_14 = 0; (int)local_14 < 0xd; local_14 = local_14 + 1) {
      (&DAT_006515fa)[local_14 * 0x62] = 0;
    }
  }
  DAT_0069d23c = 0;
  local_14 = 0;
  do {
    if (0x26 < (int)local_14) {
      for (local_14 = 0; (int)local_14 < 0x1e; local_14 = local_14 + 1) {
        (&DAT_006b1cb2)[local_14 * 0xd] = 0;
      }
      FUN_00411de0(s_racepan_pcx_0071889c,0,0,0x280,0x1cc,0x14);
      DAT_00662c78 = DAT_0066d3b4 / 0x1b8;
      FUN_00526e60();
      DAT_0064604a = 0xffff;
      _DAT_0066d3b0 = 0;
      _DAT_006514d0 = 0;
      _DAT_00645dac = 0;
      _DAT_00645fc8 = 0;
      for (local_14 = 0; (int)local_14 < 0x32; local_14 = local_14 + 1) {
        (&DAT_0066d1c0)[local_14] = 0;
      }
      FUN_00481270(0);
      return;
    }
    *(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8) = (short)((int)local_14 / 3);
    *(char *)(local_14 * 0x606 + 0x26 + DAT_00638ba8) = (char)((int)local_14 % 3);
    sVar1 = FUN_004417d0((int)*(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8),
                         *(undefined1 *)(local_14 * 0x606 + 0x26 + DAT_00638ba8));
    *(short *)(local_14 * 0x606 + 0x22 + DAT_00638ba8) = sVar1 + -1;
    *(undefined1 *)(local_14 * 0x606 + 0x2a + DAT_00638ba8) = 0;
    *(ushort *)(local_14 * 0x606 + 0x74 + DAT_00638ba8) =
         *(ushort *)(local_14 * 0x606 + 0x74 + DAT_00638ba8) & 0x220;
    *(undefined1 *)(local_14 * 0x606 + 0x21 + DAT_00638ba8) = 0;
    *(undefined1 *)(local_14 * 0x606 + 0x18 + DAT_00638ba8) = 0;
    *(undefined2 *)(local_14 * 0x606 + 0xe + DAT_00638ba8) = 0;
    *(undefined2 *)(local_14 * 0x606 + 0x6c + DAT_00638ba8) = 0x73;
    *(undefined2 *)(local_14 * 0x606 + 0x7a + DAT_00638ba8) = 1;
    *(undefined2 *)(local_14 * 0x606 + 0x28 + DAT_00638ba8) = 4;
    *(undefined2 *)(local_14 * 0x606 + 0x576 + DAT_00638ba8) =
         *(undefined2 *)
          (&DAT_006b47f4 +
          *(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 +
          (uint)*(byte *)(local_14 * 0x606 + 0x26 + DAT_00638ba8) * 0x90);
    *(undefined2 *)(local_14 * 0x606 + 0x50e + DAT_00638ba8) = 0;
    *(undefined1 *)(local_14 * 0x606 + 0x50d + DAT_00638ba8) = 0;
    (&DAT_00647460)[local_14] = 0;
    *(undefined2 *)(local_14 * 0x606 + 100 + DAT_00638ba8) = 0;
    *(undefined2 *)(local_14 * 0x606 + 0x78 + DAT_00638ba8) = 0;
    *(undefined1 *)(local_14 * 0x606 + 0x7e + DAT_00638ba8) = 5;
    *(undefined1 *)(local_14 * 0x606 + 0x510 + DAT_00638ba8) = 0;
    FUN_00489940(local_14);
    if (param_1 != 1) {
      *(undefined2 *)(local_14 * 0x606 + 0x4fc + DAT_00638ba8) = 9999;
      *(undefined2 *)(local_14 * 0x606 + 0x4fe + DAT_00638ba8) = 9999;
      *(undefined2 *)(local_14 * 0x606 + 0x500 + DAT_00638ba8) = 9999;
      *(undefined2 *)(local_14 * 0x606 + 0x502 + DAT_00638ba8) = 0;
    }
    if (DAT_0066d262 == 0) {
      *(short *)(local_14 * 0x606 + 4 + DAT_00638ba8) = DAT_0066d3b4 - ((short)local_14 * 10 + 2);
      *(short *)(local_14 * 0x606 + DAT_00638ba8) =
           (&DAT_00678a00)[*(short *)(local_14 * 0x606 + 4 + DAT_00638ba8)] + -4;
      *(short *)(local_14 * 0x606 + 2 + DAT_00638ba8) =
           *(short *)(&DAT_00678a02 + *(short *)(local_14 * 0x606 + 4 + DAT_00638ba8) * 2) + -4;
      *(undefined2 *)(local_14 * 0x606 + 10 + DAT_00638ba8) =
           *(undefined2 *)
            ((int)&DAT_006811a6 +
            ((int)*(short *)(local_14 * 0x606 + 4 + DAT_00638ba8) & 0xfffffffeU) * 7);
      if ((local_14 & 1) == 0) {
        *(undefined2 *)(local_14 * 0x606 + 0x62 + DAT_00638ba8) = 0xfffc;
        *(undefined2 *)(local_14 * 0x606 + 0x66 + DAT_00638ba8) = 0xfffc;
      }
      else {
        *(undefined2 *)(local_14 * 0x606 + 0x62 + DAT_00638ba8) = 4;
        *(undefined2 *)(local_14 * 0x606 + 0x66 + DAT_00638ba8) = 4;
      }
      uVar2 = FUN_004a1b80(local_14,(int)*(short *)(local_14 * 0x606 + 0x66 + DAT_00638ba8));
      local_10 = (undefined2)uVar2;
      *(undefined2 *)(local_14 * 0x606 + DAT_00638ba8) = local_10;
      uStack_e = (undefined2)((uint)uVar2 >> 0x10);
      *(undefined2 *)(local_14 * 0x606 + 2 + DAT_00638ba8) = uStack_e;
    }
    *(undefined2 *)(local_14 * 0x606 + 0x6e + DAT_00638ba8) = 0x17;
    *(undefined2 *)(local_14 * 0x606 + 0x70 + DAT_00638ba8) = 0x17;
    *(undefined2 *)(local_14 * 0x606 + 0x72 + DAT_00638ba8) = 0x17;
    if (param_1 != 1) {
      *(undefined2 *)(local_14 * 0x606 + 0x4f8 + DAT_00638ba8) = 9999;
      *(undefined2 *)(local_14 * 0x606 + 0x4f6 + DAT_00638ba8) =
           *(undefined2 *)(local_14 * 0x606 + 0x4f8 + DAT_00638ba8);
      *(undefined2 *)(local_14 * 0x606 + 0x4f4 + DAT_00638ba8) =
           *(undefined2 *)(local_14 * 0x606 + 0x4f6 + DAT_00638ba8);
    }
    memset((void *)(local_14 * 0x606 + DAT_00638ba8 + 0x3ca),0,0xdc);
    memset((void *)(local_14 * 0x606 + DAT_00638ba8 + 0x19a),0,0xdc);
    if (param_1 != 1) {
      for (local_18 = 1; local_18 < 8; local_18 = local_18 + 1) {
        *(undefined1 *)(local_18 * 3 + local_14 * 0x606 + 0x517 + DAT_00638ba8) = 0;
      }
      *(undefined1 *)(local_14 * 0x606 + 0x517 + DAT_00638ba8) = 9;
      *(undefined1 *)(local_14 * 0x606 + 0x519 + DAT_00638ba8) = 100;
      *(undefined1 *)(local_14 * 0x606 + 0x518 + DAT_00638ba8) = 0;
      *(undefined1 *)(local_14 * 0x606 + 0x511 + DAT_00638ba8) = 0;
      *(undefined1 *)(local_14 * 0x606 + 0x510 + DAT_00638ba8) = 0;
      FUN_00516ca0(local_14);
      if ((((*(ushort *)(&DAT_006515d4 + *(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8) * 0x62)
            & 1) == 0) &&
          ((short)(ushort)*(byte *)(local_14 * 0x606 + 0x26 + DAT_00638ba8) <
           *(short *)(&DAT_006515b6 + *(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8) * 0x62)))
         && ((short)(ushort)*(byte *)(local_14 * 0x606 + 0x26 + DAT_00638ba8) <
             *(short *)(&DAT_006515b8 + *(short *)(local_14 * 0x606 + 0x24 + DAT_00638ba8) * 0x62)))
      {
        if (FUN_00489540(local_14) != 0) {
          *(undefined1 *)(local_14 * 0x606 + 0x514 + DAT_00638ba8) = 0;
          goto LAB_00488afd;
        }
      }
      *(undefined2 *)(local_14 * 0x606 + 6 + DAT_00638ba8) = 0x8e;
      *(undefined1 *)(local_14 * 0x606 + 0x514 + DAT_00638ba8) = 100;
    }
LAB_00488afd:
    *(undefined2 *)(local_14 * 0x606 + 0x5b0 + DAT_00638ba8) = 9999;
    *(undefined2 *)(local_14 * 0x606 + 0x5b2 + DAT_00638ba8) = 9999;
    *(undefined2 *)(local_14 * 0x606 + 0x5b4 + DAT_00638ba8) = 9999;
    *(undefined2 *)(local_14 * 0x606 + 0x5aa + DAT_00638ba8) = 9999;
    memset((void *)(local_14 * 0x606 + DAT_00638ba8 + 0x5b8),0,0x4e);
    local_14 = local_14 + 1;
  } while( true );
}
