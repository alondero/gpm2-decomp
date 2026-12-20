// MATCH: partial (masked 99.9%, 0 differ)
// Oracle function at virtual address 0x004a5ce0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006515b0;
extern unsigned char DAT_006515b8;
extern unsigned char DAT_006515ba;
extern unsigned char DAT_006515bc;
extern unsigned char DAT_006515c8;
extern unsigned char DAT_006515cc;
extern unsigned char DAT_006515d0;
extern unsigned char DAT_00651610;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00718b38;
extern unsigned char DAT_00718b3c;
extern unsigned char DAT_00718b48;
extern unsigned char DAT_00718b4c;
extern unsigned char DAT_00718b50;
extern unsigned char DAT_00718b54;
extern unsigned char DAT_00718b58;
extern char s__d____00718b40[];
int FUN_004433b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004a6300();
int FUN_004a7600(int param_1);
int FUN_004a76f0(int param_1);
int sprintf();
int strcpy();

void FUN_004a5ce0(int param_1,int param_2)

{
#pragma pack(push, 1)
  struct {
    unsigned char _padlo[8];
    char *local_34;
    int local_38;
    int local_30;
    undefined4 uVar1;
    uint local_2c;
    char local_28 [32];
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_30 = 0x78;
  if (4 <= param_1) {
    if (6 <= param_1) {
      _f.local_38 = param_1 * 0x14 + 0xa0;
    }
    else {
      _f.local_38 = param_1 * 0x14 + 0x82;
    }
  }
  else {
    _f.local_38 = param_1 * 0x14 + 100;
  }
  FUN_0049d850(_f.local_30 + 0xa0,_f.local_38,0x36,0x10);
  if (param_1 == 6) {
    _f.local_2c = (uint)(byte)(&DAT_00651610)[DAT_0069c994 * 0x62];
    _f.local_8 = 4;
  }
  else {
    _f.local_2c = (uint)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62);
    _f.local_8 = (int)*(short *)(&DAT_006515bc + param_1 * 2 + DAT_0069c994 * 0x62);
  }
  FUN_00476150(_f.local_30,_f.local_38,100,0x10,_f.local_2c,_f.local_8,4);
  DAT_006dd4f8 = 0xb;
  if (param_1 == 6) {
    LoadStringA(DAT_006f7348,_f.local_2c + 600,&DAT_006dace0,0xff);
    _f.local_34 = &DAT_006dace0;
    strcpy(_f.local_28,_f.local_34);
    FUN_004433b0(_f.local_28,_f.local_30 + 0x9b,_f.local_38,0x28,0);
  }
  else if (param_1 < 5) {
    sprintf(_f.local_28,&DAT_00718b38,
            (int)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62));
    _f.uVar1 = FUN_004433b0(_f.local_28,_f.local_30 + 0x9b,_f.local_38,0x28,0);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348,0x1c1b,&DAT_006dace0,0xff);
    _f.local_34 = &DAT_006dace0;
    _f.uVar1 = FUN_004433b0(_f.local_34,_f.uVar1,_f.local_38,0x28,0);
    DAT_006dd4f8 = 0xb;
    sprintf(_f.local_28,&DAT_00718b3c,
            (int)*(short *)(&DAT_006515bc + param_1 * 2 + DAT_0069c994 * 0x62));
    FUN_004433b0(_f.local_28,_f.uVar1,_f.local_38,0x28,0);
  }
  else if (param_1 == 5) {
    sprintf(_f.local_28,s__d____00718b40,(int)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62));
    FUN_004433b0(_f.local_28,_f.local_30 + 0x9b,_f.local_38,0x28,0);
  }
  if (param_1 < 4) {
    FUN_004a6300(&DAT_00718b48,
                 (int)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62) *
                 *(int *)(&DAT_006515c8 + DAT_0069c994 * 0x62),_f.local_30 + 0xd7,_f.local_38,0x3c,0);
  }
  else if (param_1 == 4) {
    FUN_004a6300(&DAT_00718b4c,
                 (int)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62) *
                 *(int *)(&DAT_006515cc + DAT_0069c994 * 0x62),_f.local_30 + 0xd7,_f.local_38,0x3c,0);
  }
  else if (param_1 == 5) {
    FUN_004a6300(&DAT_00718b50,
                 (int)*(short *)(&DAT_006515b0 + param_1 * 2 + DAT_0069c994 * 0x62) *
                 *(int *)(&DAT_006515d0 + DAT_0069c994 * 0x62),_f.local_30 + 0xd7,_f.local_38,0x3c,0);
  }
  else if (param_1 == 6) {
    FUN_004a6300(&DAT_00718b54,FUN_004a76f0(DAT_0069c994),_f.local_30 + 0xd7,_f.local_38,0x3c,0);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1c1c,&DAT_006dace0,0xff);
  _f.local_34 = &DAT_006dace0;
  _f.uVar1 = FUN_004433b0(_f.local_34,0x1e,0x133,0x82,0);
  DAT_006dd4f8 = 0xb;
  FUN_004a6300(&DAT_00718b58,FUN_004a7600(DAT_0069c994),_f.uVar1,0x133,0x3c,0);
  if (param_2 != 0) {
    FUN_0044d6a0(_f.local_30,_f.local_38,0x140,0x11);
    FUN_0044d6a0(_f.local_30 + 0x64,_f.local_38,0xdc,0x28);
    FUN_0044d6a0(0x1e,0x136,0x6e,0x11);
  }
}
