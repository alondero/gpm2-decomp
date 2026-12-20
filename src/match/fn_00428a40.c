// MATCH: partial (masked 93.4%, 38 differ)
// Oracle function at virtual address 0x00428a40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c920;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern int DAT_006b7414;
extern char DAT_006b7424;
extern unsigned int DAT_006b7568;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_00715f3c;
extern char DAT_00715f40;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
undefined4 FUN_004290b0(int param_1);
undefined4 FUN_00429720(int param_1);
undefined4 FUN_0042b270(undefined4 param_1,undefined4 param_2);
int FUN_0042b350(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
char * FUN_00477ad0(char *param_1,char *param_2);
char *FUN_004a6370(int param_1);
char *FUN_004a63f0(int param_1, int param_2);
int sprintf();

void FUN_00428a40(void)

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
  } s;
  undefined1 local_pad[32];

  int iVar1;
  undefined4 uVar2;
  short iVar3;
  undefined1 local_194 [80];
  uint local_144;
  int local_140;
  int local_13c;
  int local_138;
  char local_134 [300];
  uint local_8;
  
  local_13c = 0x54;
  local_138 = DAT_006e8eec + 0x19;
  DAT_006dd4f8 = 0xb;
  if (DAT_006e9328 == '\b') {
    local_144 = (uint)(byte)(&DAT_006adb21)[DAT_006b7568 * 0xae];
    local_8 = (uint)(byte)(&DAT_006adb22)[DAT_006b7568 * 0xae];
    local_140 = FUN_0042b270(local_144,local_8);
    if (DAT_006e8b04 == 0xe) {
      if (FUN_0042b350(DAT_0069c994) != 0) {
        local_13c = local_13c + 0x10;
        LoadStringA(DAT_006f7348,0x3bb2,&DAT_006dace0,0xff);
        s.slot0 = &DAT_006dace0;
        FUN_004039a0(s.slot0,local_138,local_13c,0);
      }
      else {
        local_13c = local_13c + 0x10;
        LoadStringA(DAT_006f7348,0x220c,&DAT_006dace0,0xff);
        s.slot1 = &DAT_006dace0;
        FUN_004039a0(s.slot1,local_138,local_13c,0);
      }
      if (DAT_006b7414 != 0) {
        FUN_00477ad0(DAT_0069c920,local_194);
        LoadStringA(DAT_006f7348,0x1feb,&DAT_006dace0,0xff);
        s.slot2 = &DAT_006dace0;
        sprintf(local_134,s.slot2,FUN_004a63f0(&DAT_00715f3c,DAT_006b7414,local_194));
        local_13c = local_13c + 0x10;
        FUN_004039a0(local_134,local_138,local_13c,0);
        local_13c = local_13c + 0x10;
        local_13c = local_13c + 0x10;
        LoadStringA(DAT_006f7348,0x1fec,&DAT_006dace0,0xff);
        s.slot3 = &DAT_006dace0;
        FUN_004039a0(s.slot3,local_138,local_13c,0);
        if (local_140 != 0) {
          LoadStringA(DAT_006f7348,0x1fe0,&DAT_006dace0,0xff);
          s.slot4 = &DAT_006dace0;
          uVar2 = FUN_004a6370(local_140);
          uVar2 = FUN_004087b0((&DAT_0069eee4)[(DAT_0069c99c + 4) * 0x34 + local_144 * 0xe78],uVar2)
          ;
          sprintf(local_134,s.slot4,local_194,uVar2);
          local_13c = local_13c + 0x10;
          FUN_004039a0(local_134,local_138,local_13c,0);
        }
      }
    }
    else {
      iVar1 = FUN_004417d0((int)DAT_006dc7e0,DAT_0069c99c) + -1;
      iVar3 = FUN_00429720(DAT_006b7424);
      if (iVar3 == 0) {
        LoadStringA(DAT_006f7348,0x3b8a,&DAT_006dace0,0xff);
        s.slot5 = &DAT_006dace0;
        uVar2 = FUN_004087b0(DAT_0069c994);
        uVar2 = FUN_004087b0(DAT_0069c994,
                             &DAT_0069e0f0 +
                             (uint)(byte)(&DAT_0069eb30)
                                         [(uint)(byte)(&DAT_006adb21)[DAT_0069c994 * 0xae] * 0xe78]
                             * 0x14,uVar2);
        sprintf(local_134,s.slot5,uVar2);
        FUN_004039a0(local_134,local_138,local_13c,0);
      }
      else {
        iVar3 = FUN_004290b0(iVar1);
        if ((iVar3 == 0) || (iVar1 < 0)) {
          LoadStringA(DAT_006f7348,0x1fea,&DAT_006dace0,0xff);
          s.slot6 = &DAT_006dace0;
          FUN_004039a0(s.slot6,local_138,local_13c,0);
        }
        else {
          LoadStringA(DAT_006f7348,0x2782,&DAT_006dace0,0xff);
          s.slot7 = &DAT_006dace0;
          uVar2 = FUN_004087b0(DAT_0069c994,(&DAT_006adb29)[iVar1 * 0xae]);
          sprintf(local_134,s.slot7,uVar2);
          FUN_004039a0(local_134,local_138,local_13c,0);
          local_13c = local_13c + 0x10;
        }
        local_13c = local_13c + 0x10;
        local_13c = local_13c + 0x10;
        if (DAT_006b7414 != 0) {
          LoadStringA(DAT_006f7348,0x1feb,&DAT_006dace0,0xff);
          s.slot8 = &DAT_006dace0;
          uVar2 = FUN_004a63f0(&DAT_00715f40,DAT_006b7414,DAT_0069c920);
          sprintf(local_134,s.slot8,uVar2);
          FUN_004039a0(local_134,local_138,local_13c,0);
          local_13c = local_13c + 0x10;
        local_13c = local_13c + 0x10;
        }
        if (local_140 != 0) {
          LoadStringA(DAT_006f7348,0x1fe0,&DAT_006dace0,0xff);
          s.slot9 = &DAT_006dace0;
          uVar2 = FUN_004a6370(local_140);
          uVar2 = FUN_004087b0((&DAT_0069eee4)[(DAT_0069c99c + 4) * 0x34 + local_144 * 0xe78],uVar2)
          ;
          sprintf(local_134,s.slot9,local_194,uVar2);
          local_13c = local_13c + 0x10;
          FUN_004039a0(local_134,local_138,local_13c,0);
        }
      }
    }
  }
}
