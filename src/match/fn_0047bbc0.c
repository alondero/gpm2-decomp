// MATCH: partial (masked 84.7%, 117 differ)
// Oracle function at virtual address 0x0047bbc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern unsigned char DAT_0069ee10;
extern char DAT_0069ee24;
extern char DAT_0069ee74;
extern char DAT_0069ee88;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716250;
extern char DAT_00718688;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00403830(long param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530();
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0043d6a0(int param_1,char *param_2);
int FUN_0047c3e0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9);
int sprintf();

void FUN_0047bbc0(void)

{
  uint uVar1;
  int iVar2;
  int local_54;
  uint local_50;
  undefined1 local_4c [12];
  uint local_40;
  uint local_3c;
  int local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  int local_24;
  int local_20;
  char local_1c [20];
  uint local_8;
  
  local_8 = 0;
  local_38 = 0xaa;
  local_24 = 0x10e;
  local_40 = 0;
  local_34 = 0;
  for (local_54 = 0; (uVar1 = local_34, (int)local_54 + 0) < 0x10; local_54 = local_54 + 1) {
    local_40 = 0;
    for (local_8 = 0; local_8 < 0x16; local_8 = local_8 + 1) {
      if (((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_8] != -1) &&
         ((byte)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + local_8] != local_54 &&
          -1 < (int)((char)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + local_8] - local_54))) {
        local_40 = local_40 +
                   *(uint *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78 + local_8 * 4) /
                   (uint)(byte)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + local_8];
      }
    }
    for (local_8 = 0; (int)local_8 < 0x14; local_8 = local_8 + 1) {
      if (((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] == '\0') &&
         ((byte)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + local_8] != local_54 &&
          -1 < (int)((char)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + local_8] - local_54))) {
        local_40 = local_40 +
                   *(uint *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + local_8 * 4) /
                   (uint)(byte)(&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + local_8];
      }
    }
    if (local_34 < local_40) {
      local_34 = local_40;
    }
  }
  local_30 = local_34;
  if ((local_34 / 100) * 100 - local_34 != 0) {
    local_34 = (local_34 / 100 + 1) * 100;
  }
  local_34 = local_34 / 10;
  if ((local_34 / 100) * 100 - local_34 != 0) {
    local_34 = (local_34 / 100 + 1) * 100;
  }
  if (local_34 < 10000) {
    local_50 = 10;
    local_3c = 1;
  }
  else if (local_34 < 100000) {
    local_50 = 100;
    local_3c = 10;
  }
  else {
    local_50 = 1000;
    local_3c = 100;
  }
  local_2c = (uVar1 / 1000) * 1000;
  local_50 = local_50 / local_3c;
  local_34 = local_34 * 10;
  DAT_006dd4f8 = 0xb;
  for (local_54 = 0; (int)local_54 < 0xb; local_54 = local_54 + 1) {
    iVar2 = FUN_00403830((local_2c / 10) * local_54,0x6e,local_24 - (local_54 * 0x11 + 7),0,
                         local_24 + 1 + local_54 * -0x11,0x9f,local_24 + 1 + local_54 * -0x11,0xb);
    FUN_00405530(iVar2 + 2);
  }
  FUN_00405530(0x9f,local_24 + 1,0x212,local_24 + 1,0xb);
  FUN_00405530(0x9f,local_24 - local_38,0x9f,local_24 + 1,0xb);
  for (local_54 = 0; (int)local_54 < 0x10; local_54 = local_54 + 1) {
    local_40 = 0;
    for (local_8 = 0; local_8 < 0x16; local_8 = local_8 + 1) {
      if (((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + local_8] != -1) &&
         ((byte)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + local_8] != local_54 &&
          -1 < (int)((char)(&DAT_0069edb6)[DAT_006dc7e0 * 0xe78 + local_8] - local_54))) {
        local_40 = local_40 +
                   *(uint *)(&DAT_0069ed3e + DAT_006dc7e0 * 0xe78 + local_8 * 4) /
                   (uint)(byte)(&DAT_0069edd4)[DAT_006dc7e0 * 0xe78 + local_8];
      }
    }
    local_28 = (local_40 * local_38) / local_34;
    FUN_0047c3e0(local_54 * 0x17 + 0xa0,local_24,0x12,-local_28,8,10,0xdc,0xca,0xbc);
    local_20 = 0;
    for (local_8 = 0; (int)local_8 < 0x14; local_8 = local_8 + 1) {
      if (((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + local_8] == '\0') &&
         ((byte)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + local_8] != local_54 &&
          -1 < (int)((char)(&DAT_0069ee74)[DAT_006dc7e0 * 0xe78 + local_8] - local_54))) {
        local_20 = local_20 +
                   *(uint *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + local_8 * 4) /
                   (uint)(byte)(&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + local_8];
      }
    }
    FUN_0047c3e0(local_54 * 0x17 + 0xa0,local_24 - local_28,0x12,
                 -((uint)(local_20 * local_38) / local_34),8,10,100,0xe0,0x19);
    if ((int)((int)DAT_0069eb24 + local_54) < (int)(uint)DAT_0069cf0c) {
      FUN_004037b0((int)DAT_0069eb24 + local_54 + 1,local_54 * 0x17 + 0xaa,local_24 + 3,0);
    }
    else {
      FUN_004037b0((int)DAT_0069eb24 + local_54 + -0xf,local_54 * 0x17 + 0xaa,local_24 + 3,0);
    }
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x18ba,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0x145,local_24 + 0x11,0);
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x18bb,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0xd2,local_24 + 0x13,0);
  LoadStringA(DAT_006f7348,0x18bc,&DAT_006dace0,0xff);
  FUN_004039a0(&DAT_006dace0,0xd2,local_24 + 0x28,0);
  FUN_00427b70(0x6e,local_24 + 0x13,0x5a,0xf,0xca);
  FUN_00427b70(0x6e,local_24 + 0x28,0x5a,0xf,0xe0);
  DAT_006dd4f8 = 0xdc;
  FUN_0043d6a0((int)DAT_00716250,local_4c);
  if (local_50 == 1) {
    sprintf(local_1c,&DAT_00718688,local_4c);
  }
  else {
    LoadStringA(DAT_006f7348,0x18bd,&DAT_006dace0,0xff);
    sprintf(local_1c,&DAT_006dace0,local_50,local_4c);
  }
  FUN_004039a0(local_1c,0x6e,0x4e,0);
}
