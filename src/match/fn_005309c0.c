// MATCH: exact
// Oracle function at virtual address 0x005309c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern unsigned char DAT_00645dda;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned short DAT_006b1ca0;
extern unsigned short DAT_006b1ca2;
extern unsigned char DAT_006b1ca4;
extern unsigned char DAT_006b1ca8;
extern unsigned char DAT_006b1caa;
extern unsigned short DAT_006b1cac;
extern unsigned short DAT_006b1cb2;
extern unsigned short DAT_006b1fac;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7350;
extern unsigned char DAT_0071c7a8;
extern char s___2d__0071c7ac[];
extern char s___2d___2d___3d_0071c7c0[];
extern char s__________0071c7b4[];
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004a9d50(void);
int FUN_00507e90(void);
int FUN_00509e50(int param_1);
int sprintf();
int strcpy();

void FUN_005309c0(byte *param_1)

{
#pragma pack(push, 1)
  struct {
    char *slot2;
    int y0;
    char *slot1;
    char *slot0;
    int row;
    int y;
    int x;
    byte *cursor;
    byte *base;
    int count;
    char text [200];
  } fr;
#pragma pack(pop)
  
  fr.cursor = param_1;
  fr.base = fr.cursor;
  FUN_00507e90();
  FUN_004a9d50();
  if (fr.cursor[2] != 0) {
    LoadStringA(DAT_006f7348,0x2670,&DAT_006dace0,0xff);
    fr.slot0 = &DAT_006dace0;
    sprintf(fr.text,fr.slot0,(uint)fr.cursor[4],(uint)fr.cursor[5],(int)*(short *)(fr.cursor + 6));
    DAT_006dd4f8 = 0xdc;
    FUN_004039a0(fr.text,8,0x178,0);
  }
  DAT_006dd4f8 = 0xdc;
  FUN_004091c0(fr.cursor[1] + 0x4e,0x140,0x176,0x14,0x14,DAT_006f7350);
  LoadStringA(DAT_006f7348,fr.cursor[1] + 0x267b,&DAT_006dace0,0xff);
  fr.slot1 = &DAT_006dace0;
  FUN_004039a0(fr.slot1,0x159,0x178,0);
  fr.count = (uint)*fr.cursor;
  DAT_006b1fac = (ushort)fr.count;
  for (fr.row = 0; fr.row < ((int)(uint)fr.count + 0); fr.row = fr.row + 1) {
    fr.cursor = fr.cursor + 8;
    if (fr.row >= 0xd) {
      fr.x = 0x144;
    }
    else {
      fr.x = 7;
    }
    if (fr.row >= 0xd) {
      fr.y0 = (fr.row + -0xd) * 0x10;
    }
    else {
      fr.y0 = fr.row << 4;
    }
    fr.y = fr.y0 + 0x98;
    if (*(short *)(fr.cursor + 6) == 9999) {
      strcpy(fr.text,&DAT_0071c7a8);
    }
    else {
      sprintf(fr.text,s___2d__0071c7ac,fr.row + 1);
    }
    (&DAT_006b1cb2)[fr.row * 0xd] = (ushort)fr.cursor[3];
    if (fr.cursor[3] == 1) {
      if ((&DAT_0069eb3b)[(uint)fr.cursor[1] * 0xe78] == '\x01') {
        DAT_006dd4f8 = 0xdc;
      }
      else {
        DAT_006dd4f8 = 0xb;
      }
    }
    else {
      DAT_006dd4f8 = 100;
    }
    FUN_004039a0(fr.text,fr.x,fr.y,0);
    FUN_004039a0(FUN_004087b0((uint)fr.cursor[0]),fr.x + 0x16,fr.y,0);
    FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[(uint)fr.cursor[1] * 0xe78] * 0x14,
                 fr.x + 0x8a,fr.y,0);
    if (*(short *)(fr.cursor + 6) == 9999) {
      strcpy(fr.text,s__________0071c7b4);
    }
    else {
      sprintf(fr.text,s___2d___2d___3d_0071c7c0,(uint)fr.cursor[4],(uint)fr.cursor[5],
              (int)*(short *)(fr.cursor + 6));
    }
    (&DAT_006b1ca2)[fr.row * 0xd] = (ushort)fr.cursor[0];
    *(ushort *)(&DAT_006b1ca4 + fr.row * 0x1a) = (ushort)fr.cursor[1];
    *(ushort *)(&DAT_006b1ca8 + fr.row * 0x1a) = (ushort)fr.cursor[4];
    *(ushort *)(&DAT_006b1caa + fr.row * 0x1a) = (ushort)fr.cursor[5];
    (&DAT_006b1cac)[fr.row * 0xd] = *(undefined2 *)(fr.cursor + 6);
    (&DAT_006b1ca0)[fr.row * 0xd] = (ushort)fr.cursor[2];
    FUN_004039a0(fr.text,fr.x + 0xe0,fr.y,0);
  }
  FUN_0044d6a0(0,0,0x280,0x1cc);
  fr.cursor = fr.base;
  if (fr.cursor[2] != 0) {
    if (fr.cursor[3] != 0) {
      fr.cursor = fr.cursor + 8;
      LoadStringA(DAT_006f7348,0x3b10,&DAT_006dace0,0xff);
      fr.slot2 = &DAT_006dace0;
      sprintf(fr.text,fr.slot2,FUN_004087b0((uint)fr.cursor[0]),(uint)fr.cursor[4],(uint)fr.cursor[5],
              (int)*(short *)(fr.cursor + 6));
    }
    *(unsigned char *)&DAT_006b1fac = (unsigned char)fr.count;
    DAT_00645dda = (unsigned char)DAT_006b1fac;
    FUN_00509e50(0x7f00);
  }
}
