// MATCH: partial (masked 89.1%, 125 differ)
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
  undefined1 local_pad[16];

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
    char *slot12;
    char *slot13;
    char *slot14;
    char *slot15;
    char *slot16;
    char *slot17;
    char *slot18;
    char *slot19;
    char *slot20;
    char *slot21;
    char *slot22;
    char *slot23;
    char *slot24;
    char *slot25;
    char *slot26;
    char *slot27;
    char *slot28;
    char *slot29;
    char *slot30;
    char *slot31;
    char *slot32;
    char *slot33;
    char *slot34;
  } s;
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int local_12c;
  int local_128;
  int local_108;
  char local_104 [252];
  int local_8;
  
  local_8 = 0;
  iVar1 = FUN_004417d0(DAT_006e8b04,0);
  iVar2 = FUN_004417d0(DAT_006e8b04,1);
  iVar3 = FUN_004417d0(DAT_006e8b04,2);
  FUN_0040bd30(6);
  FUN_00429f90();
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x131,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_004039a0(s.slot0,10,0x1a,6);
  LoadStringA(DAT_006f7348,0x132,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_004039a0(s.slot1,0xdf,0x1a,6);
  LoadStringA(DAT_006f7348,0x133,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,0x1b4,0x19,6);
  for (; local_8 < 3; local_8 = local_8 + 1) {
    local_128 = 10;
    if (local_8 == 1) {
      local_128 = 0xdf;
      local_12c = iVar2 + -1;
    }
    else {
      local_12c = iVar1 + -1;
      if (local_8 == 2) {
        local_128 = 0x1b4;
        local_12c = iVar3 + -1;
      }
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x18e4,&DAT_006dace0,0xff);
    s.slot3 = &DAT_006dace0;
    FUN_004039a0(s.slot3,local_128,0xbb,6);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348,0x18e5,&DAT_006dace0,0xff);
    s.slot4 = &DAT_006dace0;
    FUN_004039a0(s.slot4,local_128,0x3c,0);
    LoadStringA(DAT_006f7348,0x18e6,&DAT_006dace0,0xff);
    s.slot5 = &DAT_006dace0;
    FUN_004039a0(s.slot5,local_128,0x4b,0);
    LoadStringA(DAT_006f7348,0x18e7,&DAT_006dace0,0xff);
    s.slot6 = &DAT_006dace0;
    FUN_004039a0(s.slot6,local_128,0x5a,0);
    LoadStringA(DAT_006f7348,0x18e8,&DAT_006dace0,0xff);
    s.slot7 = &DAT_006dace0;
    FUN_004039a0(s.slot7,local_128,0x69,0);
    LoadStringA(DAT_006f7348,0x18e9,&DAT_006dace0,0xff);
    s.slot8 = &DAT_006dace0;
    FUN_004039a0(s.slot8,local_128,0x78,0);
    LoadStringA(DAT_006f7348,0x18ea,&DAT_006dace0,0xff);
    s.slot9 = &DAT_006dace0;
    FUN_004039a0(s.slot9,local_128,0x87,0);
    LoadStringA(DAT_006f7348,0x18eb,&DAT_006dace0,0xff);
    s.slot10 = &DAT_006dace0;
    FUN_004039a0(s.slot10,local_128,0x96,0);
    LoadStringA(DAT_006f7348,0x18ec,&DAT_006dace0,0xff);
    s.slot11 = &DAT_006dace0;
    FUN_004039a0(s.slot11,local_128,0xa5,0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x18ed,&DAT_006dace0,0xff);
    s.slot12 = &DAT_006dace0;
    FUN_004039a0(s.slot12,local_128,0x12e,6);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348,0x18ee,&DAT_006dace0,0xff);
    s.slot13 = &DAT_006dace0;
    FUN_004039a0(s.slot13,local_128,0x140,0);
    LoadStringA(DAT_006f7348,0x18ef,&DAT_006dace0,0xff);
    s.slot14 = &DAT_006dace0;
    FUN_004039a0(s.slot14,local_128,0x14f,0);
    LoadStringA(DAT_006f7348,0x18f0,&DAT_006dace0,0xff);
    s.slot15 = &DAT_006dace0;
    FUN_004039a0(s.slot15,local_128,0x15e,0);
    LoadStringA(DAT_006f7348,0x18f1,&DAT_006dace0,0xff);
    s.slot16 = &DAT_006dace0;
    FUN_004039a0(s.slot16,local_128,0x16d,0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x2780,&DAT_006dace0,0xff);
    s.slot17 = &DAT_006dace0;
    sprintf(local_104,s.slot17,DAT_00716120 + 1);
    FUN_004039a0(local_104,*(int *)(&DAT_00692f7c + (local_8 + 4) * 0x40) + 3,0x183,0);
    DAT_006dd4f8 = 0xb;
    FUN_00414700(DAT_006e8b04,local_8,0);
    if (local_12c < 0) {
      LoadStringA(DAT_006f7348,0x18f2,&DAT_006dace0,0xff);
      s.slot18 = &DAT_006dace0;
      FUN_004039a0(s.slot18,local_128,0x2d,6);
    }
    else {
      DAT_006dd4f8 = 100;
      LoadStringA(DAT_006f7348,0x18f3,&DAT_006dace0,0xff);
      s.slot19 = &DAT_006dace0;
      FUN_004039a0(s.slot19,local_128,0xcd,0);
      LoadStringA(DAT_006f7348,0x18f4,&DAT_006dace0,0xff);
      s.slot20 = &DAT_006dace0;
      FUN_004039a0(s.slot20,local_128,0xdc,0);
      LoadStringA(DAT_006f7348,0x18f5,&DAT_006dace0,0xff);
      s.slot21 = &DAT_006dace0;
      FUN_004039a0(s.slot21,local_128,0xeb,0);
      LoadStringA(DAT_006f7348,0x18f6,&DAT_006dace0,0xff);
      s.slot22 = &DAT_006dace0;
      FUN_004039a0(s.slot22,local_128,0xfa,0);
      LoadStringA(DAT_006f7348,0x18f7,&DAT_006dace0,0xff);
      s.slot23 = &DAT_006dace0;
      FUN_004039a0(s.slot23,local_128,0x109,0);
      LoadStringA(DAT_006f7348,0x18f8,&DAT_006dace0,0xff);
      s.slot24 = &DAT_006dace0;
      FUN_004039a0(s.slot24,local_128,0x118,0);
      LoadStringA(DAT_006f7348,0x18f9,&DAT_006dace0,0xff);
      s.slot25 = &DAT_006dace0;
      FUN_004039a0(s.slot25,local_128 + 0x69,0xcd,0);
      LoadStringA(DAT_006f7348,0x18fa,&DAT_006dace0,0xff);
      s.slot26 = &DAT_006dace0;
      FUN_004039a0(s.slot26,local_128 + 0x69,0xdc,0);
      LoadStringA(DAT_006f7348,0x18fb,&DAT_006dace0,0xff);
      s.slot27 = &DAT_006dace0;
      FUN_004039a0(s.slot27,local_128 + 0x69,0xeb,0);
      LoadStringA(DAT_006f7348,0x18fc,&DAT_006dace0,0xff);
      s.slot28 = &DAT_006dace0;
      FUN_004039a0(s.slot28,local_128 + 0x69,0xfa,0);
      LoadStringA(DAT_006f7348,0x18fd,&DAT_006dace0,0xff);
      s.slot29 = &DAT_006dace0;
      FUN_004039a0(s.slot29,local_128 + 0x69,0x109,0);
      LoadStringA(DAT_006f7348,0x18fe,&DAT_006dace0,0xff);
      s.slot30 = &DAT_006dace0;
      FUN_004039a0(s.slot30,local_128 + 0x69,0x118,0);
      for (local_108 = 0; local_108 < 6; local_108 = local_108 + 1) {
        if ('\x04' < (char)(&DAT_006adb2b)[local_108 + local_12c * 0xae]) {
          (&DAT_006adb2b)[local_108 + local_12c * 0xae] = 4;
        }
        if ('\x04' < (char)(&DAT_006adb31)[local_108 + local_12c * 0xae]) {
          (&DAT_006adb31)[local_108 + local_12c * 0xae] = 4;
        }
        FUN_004039a0((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[local_108 + local_12c * 0xae]],
                     local_128 + 0x1a,local_108 * 0xf + 0xcd,0);
        FUN_004039a0((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb31)[local_108 + local_12c * 0xae]],
                     local_128 + 0x7e,local_108 * 0xf + 0xcd,0);
      }
      DAT_006dd4f8 = 0xb;
      uVar4 = FUN_004087b0(local_12c,local_128,0x2d,5);
      FUN_004039a0(uVar4);
      FUN_004037b0((&DAT_006adb2a)[local_12c * 0xae],local_128 + 0x1e,0x3a,3);
      if ((&DAT_006adb8b)[local_12c * 0xae] != '\0') {
        if ((&DAT_006adb8a)[local_12c * 0xae] == '\0') {
          LoadStringA(DAT_006f7348,0x23b3,&DAT_006dace0,0xff);
          s.slot31 = &DAT_006dace0;
          FUN_004039a0(s.slot31,local_128 + 0x32,0x3a,3);
        }
        else {
          LoadStringA(DAT_006f7348,0x235e,&DAT_006dace0,0xff);
          s.slot32 = &DAT_006dace0;
          FUN_004039a0(s.slot32,local_128 + 0x32,0x3a,3);
        }
      }
      FUN_004037b0(*(undefined2 *)(&DAT_006adb40 + local_12c * 0xae),local_128 + 0x5f,0x49,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb42 + local_12c * 0xae),local_128 + 0x5f,0x58,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb44 + local_12c * 0xae),local_128 + 0x5f,0x67,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb46 + local_12c * 0xae),local_128 + 0x5f,0x76,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb48 + local_12c * 0xae),local_128 + 0x5f,0x85,3);
      FUN_004037b0(*(undefined2 *)(&DAT_006adb4a + local_12c * 0xae),local_128 + 0x5f,0x94,3);
      FUN_004037b0((&DAT_006adb84)[local_12c * 0xae],local_128 + 0x82,0xa3,3);
      FUN_0042ace0(local_12c,local_128 + 0x78,0x140,0);
      uVar4 = FUN_004037b0((&DAT_006adb29)[local_12c * 0xae],local_128 + 0x78,0x14f,0);
      uVar4 = FUN_004039a0(&DAT_00715cf0,uVar4,0x14f,0);
      FUN_004037b0((&DAT_006adb28)[local_12c * 0xae],uVar4,0x14f,0);
      if (*(int *)(&DAT_006adb38 + local_12c * 0xae) == 0) {
        LoadStringA(DAT_006f7348,0x2672,&DAT_006dace0,0xff);
        s.slot33 = &DAT_006dace0;
        FUN_004039a0(s.slot33,local_128 + 0x78,0x15e,0);
      }
      else {
        FUN_00403830(*(undefined4 *)(&DAT_006adb38 + local_12c * 0xae),local_128 + 0x78,0x15e,0);
      }
      if (*(int *)(&DAT_006adb3c + local_12c * 0xae) == 0) {
        LoadStringA(DAT_006f7348,0x2672,&DAT_006dace0,0xff);
        s.slot34 = &DAT_006dace0;
        FUN_004039a0(s.slot34,local_128 + 0x78,0x16d,0);
      }
      else {
        FUN_00403830(*(undefined4 *)(&DAT_006adb3c + local_12c * 0xae),local_128 + 0x78,0x16d,0);
      }
      FUN_00414540(local_12c);
      FUN_004091c0(0,local_128 + 0x82,0x2d,0x40,0x40,DAT_00713cf0);
      FUN_004091c0((&DAT_006adb89)[local_12c * 0xae],local_128 + 0x82,0x73,0x40,0x20,DAT_006f7344);
    }
  }
}
