// MATCH: exact
// Oracle function at virtual address 0x004d8ab0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
int FUN_004417d0(uint param_1,uint param_2);
int sprintf();
int strcpy();

void FUN_004d8ab0(int param_1)

{
  struct {
    char *slot_a18_second;
    char *slot_a18_first;
    char *slot_8fe;
    char *slot_8fc_third;
    char *slot_a16_third;
    char *slot_136;
    char *slot_8fc_second;
    char *slot_a16_second;
    char *slot_135;
    char *slot_8fc_first;
    char *slot_a16_first;
    char *slot_134;
    char *slot_69;
    char *slot_68;
    char *slot_67;
    char *slot_66;
    char *slot_8fd;
    char *slot_a15;
    char *slot_a14;
    uint flags;
    int row;
    char text [300];
    uint local_c;
    int index;
  } fr;
  
  fr.row = 0x6e;
  LoadStringA(DAT_006f7348,0xa14,&DAT_006dace0,0xff);
  fr.slot_a14 = &DAT_006dace0;
  FUN_004039a0(fr.slot_a14,0x78,100,0);
  LoadStringA(DAT_006f7348,0xa15,&DAT_006dace0,0xff);
  fr.slot_a15 = &DAT_006dace0;
  sprintf(fr.text,fr.slot_a15,
          (&PTR_s_Alonso_Oil_0071e380)
          [*(int *)&((unsigned char (*)[0xb7c])(&DAT_005beb92 + DAT_0069c99c * 0x2a))[param_1][0]]);
  FUN_004039a0(fr.text,0x78,0x57,0);
  fr.row = fr.row + 0x14;
  LoadStringA(DAT_006f7348,0x8fd,&DAT_006dace0,0xff);
  fr.slot_8fd = &DAT_006dace0;
  FUN_004039a0(fr.slot_8fd,0x78,fr.row,0);
  fr.flags = *(uint *)&((unsigned char (*)[0xb7c])(&DAT_005beb96 + DAT_0069c99c * 0x2a))[param_1][0];
  if ((fr.flags & 1) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x66,&DAT_006dace0,0xff);
    fr.slot_66 = &DAT_006dace0;
    FUN_004039a0(fr.slot_66,0x96,fr.row,0);
  }
  if ((fr.flags & 2) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x67,&DAT_006dace0,0xff);
    fr.slot_67 = &DAT_006dace0;
    FUN_004039a0(fr.slot_67,0x96,fr.row,0);
  }
  if ((fr.flags & 4) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x68,&DAT_006dace0,0xff);
    fr.slot_68 = &DAT_006dace0;
    FUN_004039a0(fr.slot_68,0x96,fr.row,0);
  }
  if ((fr.flags & 8) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x69,&DAT_006dace0,0xff);
    fr.slot_69 = &DAT_006dace0;
    FUN_004039a0(fr.slot_69,0x96,fr.row,0);
  }
  if ((fr.flags & 0x10) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x134,&DAT_006dace0,0xff);
    fr.slot_134 = &DAT_006dace0;
    FUN_004039a0(fr.slot_134,0x96,fr.row,0);
    fr.local_c = (uint)(byte)(&DAT_006adb29)[(FUN_004417d0(param_1,0) - 1) * 0xae];
    LoadStringA(DAT_006f7348,0xa16,&DAT_006dace0,0xff);
    fr.slot_a16_first = &DAT_006dace0;
    sprintf(fr.text,fr.slot_a16_first,fr.local_c);
    if (fr.local_c == 1) {
      LoadStringA(DAT_006f7348,0x8fc,&DAT_006dace0,0xff);
      fr.slot_8fc_first = &DAT_006dace0;
      strcpy(fr.text,fr.slot_8fc_first);
    }
    FUN_004039a0(fr.text,0x10e,fr.row,0);
  }
  if ((fr.flags & 0x20) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x135,&DAT_006dace0,0xff);
    fr.slot_135 = &DAT_006dace0;
    FUN_004039a0(fr.slot_135,0x96,fr.row,0);
    fr.local_c = (uint)(byte)(&DAT_006adb29)[(FUN_004417d0(param_1,1) - 1) * 0xae];
    LoadStringA(DAT_006f7348,0xa16,&DAT_006dace0,0xff);
    fr.slot_a16_second = &DAT_006dace0;
    sprintf(fr.text,fr.slot_a16_second,fr.local_c);
    if (fr.local_c == 1) {
      LoadStringA(DAT_006f7348,0x8fc,&DAT_006dace0,0xff);
      fr.slot_8fc_second = &DAT_006dace0;
      strcpy(fr.text,fr.slot_8fc_second);
    }
    FUN_004039a0(fr.text,0x10e,fr.row,0);
  }
  if ((fr.flags & 0x40) != 0) {
    fr.row = fr.row + 0x10;
    LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
    fr.slot_136 = &DAT_006dace0;
    FUN_004039a0(fr.slot_136,0x96,fr.row,0);
    fr.index = FUN_004417d0(param_1,2) - 1;
    if (fr.index >= 0) {
      fr.local_c = (uint)(byte)(&DAT_006adb29)[fr.index * 0xae];
      LoadStringA(DAT_006f7348,0xa16,&DAT_006dace0,0xff);
      fr.slot_a16_third = &DAT_006dace0;
      sprintf(fr.text,fr.slot_a16_third,fr.local_c);
      if (fr.local_c == 1) {
        LoadStringA(DAT_006f7348,0x8fc,&DAT_006dace0,0xff);
        fr.slot_8fc_third = &DAT_006dace0;
        strcpy(fr.text,fr.slot_8fc_third);
      }
      FUN_004039a0(fr.text,0x10e,fr.row,0);
    }
  }
  fr.row = fr.row + 0x10;
  LoadStringA(DAT_006f7348,0x8fe,&DAT_006dace0,0xff);
  fr.slot_8fe = &DAT_006dace0;
  FUN_004039a0(fr.slot_8fe,0x78,fr.row,0);
  LoadStringA(DAT_006f7348,0xa18,&DAT_006dace0,0xff);
  fr.slot_a18_first = &DAT_006dace0;
  FUN_00427c40(fr.slot_a18_first,0x122,fr.row + 0x20,0xb);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0xa18,&DAT_006dace0,0xff);
  fr.slot_a18_second = &DAT_006dace0;
  FUN_004039a0(fr.slot_a18_second,0x122,fr.row + 0x32,0);
}
