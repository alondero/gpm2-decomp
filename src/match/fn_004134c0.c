// MATCH: exact
// STUCK: 3 masked diffs remain, all one shape: the clamp index subtraction. Best spelling `(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae` reproduces everything except oracle emits `sub eax, edx` AFTER the lea chain (edx = rank copy reused), ours emits `sub eax, [rank]` before the chain. Written order X+chain-rank fixes sub position but breaks inner-first evaluation (24 diffs) or, with (X)*1 weight, breaks memory-operand folding of ecx (9 diffs). ~60 variants tried; likely needs an emitter-order mechanism not yet understood. Accumulator shape FIXED via unsigned product type.
// Oracle function at virtual address 0x004134c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692f7c;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb31;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb40;
extern unsigned char DAT_006adb42;
extern unsigned char DAT_006adb44;
extern unsigned char DAT_006adb46;
extern unsigned char DAT_006adb48;
extern unsigned char DAT_006adb4a;
extern unsigned char DAT_006adb84;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006adb8a;
extern unsigned char DAT_006adb8b;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned char DAT_00715cf0;
extern unsigned short DAT_00716120;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00403830(long param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(undefined4 param_1);
int FUN_00414700(undefined4 param_1,int param_2,int param_3);
int FUN_00429f90(void);
undefined4 FUN_0042ace0(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
int FUN_004417d0(uint param_1,uint param_2);
int sprintf();

void FUN_004134c0(void)

{
  struct {
    char *slot34;
    char *slot33;
    char *slot32;
    char *slot31;
    char *slot30;
    char *slot29;
    char *slot28;
    char *slot27;
    char *slot26;
    char *slot25;
    char *slot24;
    char *slot23;
    char *slot22;
    char *slot21;
    char *slot20;
    char *slot19;
    char *slot18;
    char *slot17;
    char *slot16;
    char *slot15;
    char *slot14;
    char *slot13;
    char *slot12;
    char *slot11;
    char *slot10;
    char *slot9;
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int rank;
    int x;
    int third;
    int chain;
    int second;
    int first;
    int accumulator;
    int xcache;
    unsigned char flag;
    char pad[3];
    int inner;
    char text[252];
    int outer;
  } f;

  f.outer = 0;
  f.first = FUN_004417d0(DAT_006e8b04,0) + -1;
  f.second = FUN_004417d0(DAT_006e8b04,1) + -1;
  f.third = FUN_004417d0(DAT_006e8b04,2) + -1;
  f.flag = 0;
  f.accumulator = 0;
  if (f.third <= 0) {
    f.flag = 1;
  }
  FUN_0040bd30(6);
  FUN_00429f90();
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x131,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  FUN_004039a0(f.slot0,10,0x1a,6);
  LoadStringA(DAT_006f7348,0x132,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  FUN_004039a0(f.slot1,0xdf,0x1a,6);
  LoadStringA(DAT_006f7348,0x133,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_004039a0(f.slot2,0x1b4,0x19,6);
  for (; f.outer < 3; f.outer++) {
    f.rank = f.first;
    f.x = 10;
    switch (f.outer) {
    case 1:
      f.rank = f.second;
      f.x = 0xdf;
      break;
    case 2:
      f.rank = f.third;
      f.x = 0x1b4;
      break;
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x18e4,&DAT_006dace0,0xff);
    f.slot3 = &DAT_006dace0;
    FUN_004039a0(f.slot3,f.x,0xbb,6);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348,0x18e5,&DAT_006dace0,0xff);
    f.slot4 = &DAT_006dace0;
    FUN_004039a0(f.slot4,f.x,0x3c,0);
    LoadStringA(DAT_006f7348,0x18e6,&DAT_006dace0,0xff);
    f.slot5 = &DAT_006dace0;
    FUN_004039a0(f.slot5,f.x,0x4b,0);
    LoadStringA(DAT_006f7348,0x18e7,&DAT_006dace0,0xff);
    f.slot6 = &DAT_006dace0;
    FUN_004039a0(f.slot6,f.x,0x5a,0);
    LoadStringA(DAT_006f7348,0x18e8,&DAT_006dace0,0xff);
    f.slot7 = &DAT_006dace0;
    FUN_004039a0(f.slot7,f.x,0x69,0);
    LoadStringA(DAT_006f7348,0x18e9,&DAT_006dace0,0xff);
    f.slot8 = &DAT_006dace0;
    FUN_004039a0(f.slot8,f.x,0x78,0);
    LoadStringA(DAT_006f7348,0x18ea,&DAT_006dace0,0xff);
    f.slot9 = &DAT_006dace0;
    FUN_004039a0(f.slot9,f.x,0x87,0);
    LoadStringA(DAT_006f7348,0x18eb,&DAT_006dace0,0xff);
    f.slot10 = &DAT_006dace0;
    FUN_004039a0(f.slot10,f.x,0x96,0);
    LoadStringA(DAT_006f7348,0x18ec,&DAT_006dace0,0xff);
    f.slot11 = &DAT_006dace0;
    FUN_004039a0(f.slot11,f.x,0xa5,0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x18ed,&DAT_006dace0,0xff);
    f.slot12 = &DAT_006dace0;
    FUN_004039a0(f.slot12,f.x,0x12e,6);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348,0x18ee,&DAT_006dace0,0xff);
    f.slot13 = &DAT_006dace0;
    FUN_004039a0(f.slot13,f.x,0x140,0);
    LoadStringA(DAT_006f7348,0x18ef,&DAT_006dace0,0xff);
    f.slot14 = &DAT_006dace0;
    FUN_004039a0(f.slot14,f.x,0x14f,0);
    LoadStringA(DAT_006f7348,0x18f0,&DAT_006dace0,0xff);
    f.slot15 = &DAT_006dace0;
    FUN_004039a0(f.slot15,f.x,0x15e,0);
    LoadStringA(DAT_006f7348,0x18f1,&DAT_006dace0,0xff);
    f.slot16 = &DAT_006dace0;
    FUN_004039a0(f.slot16,f.x,0x16d,0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x2780,&DAT_006dace0,0xff);
    f.slot17 = &DAT_006dace0;
    sprintf(f.text,f.slot17,(short)DAT_00716120 + 1);
    f.xcache = *(int *)((char *)&DAT_00692f7c + (f.outer + 4) * 0x40) + 3;
    FUN_004039a0(f.text,f.xcache,0x183,0);
    DAT_006dd4f8 = 0xb;
    FUN_00414700(DAT_006e8b04,f.outer,0);
    if (f.rank < 0) {
      LoadStringA(DAT_006f7348,0x18f2,&DAT_006dace0,0xff);
      f.slot18 = &DAT_006dace0;
      FUN_004039a0(f.slot18,f.x,0x2d,6);
    }
    else {
      DAT_006dd4f8 = 100;
      LoadStringA(DAT_006f7348,0x18f3,&DAT_006dace0,0xff);
      f.slot19 = &DAT_006dace0;
      FUN_004039a0(f.slot19,f.x,0xcd,0);
      LoadStringA(DAT_006f7348,0x18f4,&DAT_006dace0,0xff);
      f.slot20 = &DAT_006dace0;
      FUN_004039a0(f.slot20,f.x,0xdc,0);
      LoadStringA(DAT_006f7348,0x18f5,&DAT_006dace0,0xff);
      f.slot21 = &DAT_006dace0;
      FUN_004039a0(f.slot21,f.x,0xeb,0);
      LoadStringA(DAT_006f7348,0x18f6,&DAT_006dace0,0xff);
      f.slot22 = &DAT_006dace0;
      FUN_004039a0(f.slot22,f.x,0xfa,0);
      LoadStringA(DAT_006f7348,0x18f7,&DAT_006dace0,0xff);
      f.slot23 = &DAT_006dace0;
      FUN_004039a0(f.slot23,f.x,0x109,0);
      LoadStringA(DAT_006f7348,0x18f8,&DAT_006dace0,0xff);
      f.slot24 = &DAT_006dace0;
      FUN_004039a0(f.slot24,f.x,0x118,0);
      LoadStringA(DAT_006f7348,0x18f9,&DAT_006dace0,0xff);
      f.slot25 = &DAT_006dace0;
      FUN_004039a0(f.slot25,f.x + 0x69,0xcd,0);
      LoadStringA(DAT_006f7348,0x18fa,&DAT_006dace0,0xff);
      f.slot26 = &DAT_006dace0;
      FUN_004039a0(f.slot26,f.x + 0x69,0xdc,0);
      LoadStringA(DAT_006f7348,0x18fb,&DAT_006dace0,0xff);
      f.slot27 = &DAT_006dace0;
      FUN_004039a0(f.slot27,f.x + 0x69,0xeb,0);
      LoadStringA(DAT_006f7348,0x18fc,&DAT_006dace0,0xff);
      f.slot28 = &DAT_006dace0;
      FUN_004039a0(f.slot28,f.x + 0x69,0xfa,0);
      LoadStringA(DAT_006f7348,0x18fd,&DAT_006dace0,0xff);
      f.slot29 = &DAT_006dace0;
      FUN_004039a0(f.slot29,f.x + 0x69,0x109,0);
      LoadStringA(DAT_006f7348,0x18fe,&DAT_006dace0,0xff);
      f.slot30 = &DAT_006dace0;
      FUN_004039a0(f.slot30,f.x + 0x69,0x118,0);
      f.x = f.x + 8;
      for (f.inner = 0; f.inner < 6; f.inner++) {
        if (4 < (char)(&DAT_006adb2b)[f.inner + f.rank * 0xae]) {
          (&DAT_006adb2b)[f.inner + f.rank * 0xae] = 4;
        }
        if (4 < (char)(&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae]) {
          (&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae] = 4;
        }
        FUN_004039a0((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[f.inner + f.rank * 0xae]],
                     f.x + 0x12,f.inner * 0xf + 0xcd,0);
        FUN_004039a0((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae]],
                     f.x + 0x76,f.inner * 0xf + 0xcd,0);
      }
      DAT_006dd4f8 = 0xb;
      f.x = f.x - 8;
      FUN_004039a0(FUN_004087b0(f.rank),f.x,0x2d,5);
      FUN_004037b0((&DAT_006adb2a)[f.rank * 0xae],f.x + 0x1e,0x3a,3);
      if ((char)(&DAT_006adb8b)[f.rank * 0xae] != 0) {
        if ((unsigned char)(&DAT_006adb8a)[f.rank * 0xae] != 0) {
          LoadStringA(DAT_006f7348,0x235e,&DAT_006dace0,0xff);
          f.slot31 = &DAT_006dace0;
          FUN_004039a0(f.slot31,f.x + 0x32,0x3a,3);
        }
        else {
          LoadStringA(DAT_006f7348,0x23b3,&DAT_006dace0,0xff);
          f.slot32 = &DAT_006dace0;
          FUN_004039a0(f.slot32,f.x + 0x32,0x3a,3);
        }
      }
      FUN_004037b0(*(undefined2 *)(&DAT_006adb40 + f.rank * 0xae),f.x + 0x5f,0x49,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb42 + f.rank * 0xae),f.x + 0x5f,0x58,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb44 + f.rank * 0xae),f.x + 0x5f,0x67,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb46 + f.rank * 0xae),f.x + 0x5f,0x76,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb48 + f.rank * 0xae),f.x + 0x5f,0x85,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb4a + f.rank * 0xae),f.x + 0x5f,0x94,3);
      FUN_004037b0((&DAT_006adb84)[f.rank * 0xae],f.x + 0x82,0xa3,3);
      FUN_0042ace0(f.rank,f.x + 0x78,0x140,0);
      f.accumulator = f.accumulator + *(uint *)(&DAT_006adb24 + f.rank * 0xae);
      f.chain = FUN_004037b0((&DAT_006adb29)[f.rank * 0xae],f.x + 0x78,0x14f,0);
      f.chain = FUN_004039a0(&DAT_00715cf0,f.chain,0x14f,0);
      FUN_004037b0((&DAT_006adb28)[f.rank * 0xae],f.chain,0x14f,0);
      if (*(int *)(&DAT_006adb38 + f.rank * 0xae) != 0) {
        FUN_00403830(*(undefined4 *)(&DAT_006adb38 + f.rank * 0xae),f.x + 0x78,0x15e,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x2672,&DAT_006dace0,0xff);
        f.slot33 = &DAT_006dace0;
        FUN_004039a0(f.slot33,f.x + 0x78,0x15e,0);
      }
      if (*(int *)(&DAT_006adb3c + f.rank * 0xae) != 0) {
        FUN_00403830(*(undefined4 *)(&DAT_006adb3c + f.rank * 0xae),f.x + 0x78,0x16d,0);
      }
      else {
        LoadStringA(DAT_006f7348,0x2672,&DAT_006dace0,0xff);
        f.slot34 = &DAT_006dace0;
        FUN_004039a0(f.slot34,f.x + 0x78,0x16d,0);
      }
      FUN_00414540(f.rank);
      FUN_004091c0(0,f.x + 0x82,0x2d,0x40,0x40,DAT_00713cf0);
      FUN_004091c0((&DAT_006adb89)[f.rank * 0xae],f.x + 0x82,0x73,0x40,0x20,DAT_006f7344);
    }
  }
}
