// MATCH: exact
// Oracle function at virtual address 0x004f05b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int sprintf();

void FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3)

{
#pragma pack(push, 1)
  struct {
    char * pcache5;
    char * pcache4;
    char * pcache3;
    char * pcache2;
    char * pcache1;
    char * pcache0;
    undefined4 uVar1;
    char local_d4 [200];
    undefined4 local_c;
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_c = 0x1e;
  _f.local_8 = 0x148;
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x22e4,&DAT_006dace0,0xff);
  _f.pcache0 = &DAT_006dace0;
  FUN_004039a0(_f.pcache0,_f.local_c,_f.local_8,0);
  DAT_006dd4f8 = 0xdc;
  if (param_1 != -1) {
    _f.local_8 = _f.local_8 + 0x10;
    LoadStringA(DAT_006f7348,0x22e6,&DAT_006dace0,0xff);
    _f.pcache1 = &DAT_006dace0;
    _f.uVar1 = FUN_004039a0(_f.pcache1,_f.local_c,_f.local_8,0);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(param_2,_f.uVar1,_f.local_8,0);
    DAT_006dd4f8 = 0xdc;
    _f.local_8 = _f.local_8 + 0x10;
    LoadStringA(DAT_006f7348,0x22e7,&DAT_006dace0,0xff);
    _f.pcache2 = &DAT_006dace0;
    _f.uVar1 = FUN_004039a0(_f.pcache2,_f.local_c,_f.local_8,0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x22e8,&DAT_006dace0,0xff);
    _f.pcache3 = &DAT_006dace0;
    sprintf(_f.local_d4,_f.pcache3,param_3);
    FUN_004039a0(_f.local_d4,_f.uVar1,_f.local_8,0);
  }
  else {
    _f.local_8 = _f.local_8 + 0x10;
    LoadStringA(DAT_006f7348,0x22e6,&DAT_006dace0,0xff);
    _f.pcache4 = &DAT_006dace0;
    _f.uVar1 = FUN_004039a0(_f.pcache4,_f.local_c,_f.local_8,0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x22e9,&DAT_006dace0,0xff);
    _f.pcache5 = &DAT_006dace0;
    FUN_004039a0(_f.pcache5,_f.uVar1,_f.local_8,0);
  }
}
