// MATCH: exact
// Oracle function at virtual address 0x0045b1e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b2254;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern char DAT_00717998;
extern unsigned char s_str_00718770[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004568d0(int param_1);
int FUN_0045b510(int param_1,int param_2,int param_3);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
int FUN_004a61e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int sprintf();
int strcpy();

void FUN_0045b1e0(uint param_1)

{
#pragma pack(push,1)
  struct {
    char *format3;
    char *format2;
    char *format1;
    char *text2;
    char *text;
    int iVar2;
    int val;
    int width;
    int sVar1;
    undefined1 local_5c [4];
    char *local_58;
    undefined1 local_54;
    char pad [39];
    char local_2c [40];
  } _f;
#pragma pack(pop)
  
  _f.width = 0x15c;
  FUN_00427b70(DAT_006e8eec + 0x1e,0x15d,0x109,0x10,0x3f);
  LoadStringA(DAT_006f7348,0x1a4c,&DAT_006dace0,0xff);
  _f.text = &DAT_006dace0;
  FUN_00406de0(_f.text,0x14,0x17f - DAT_006be744,0,0xb);
  switch (param_1) {
  case 0:
    LoadStringA(DAT_006f7348,0x1a4d,&DAT_006dace0,0xff);
    _f.text2 = &DAT_006dace0;
    strcpy(_f.local_2c,_f.text2);
    _f.local_54 = 0;
    break;
  default:
    _f.local_58 = (char *)FUN_0045b630(DAT_0069c994,DAT_0069c998,DAT_0069c99c,param_1 - 2,_f.local_5c);
    if (*_f.local_58 != '-') {
      _f.iVar2 = param_1 - 2;
      param_1 = (uint)(byte)*(&(&DAT_0069f16c)[(DAT_0069c994 * 926 << 2) + _f.iVar2] + DAT_0069c99c * 0x10);
      DAT_006dd4f8 = 0xe0;
      _f.val = *(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + param_1) * 6);
      if (_f.val == 0) {
        LoadStringA(DAT_006f7348,900,&DAT_006dace0,0xff);
        _f.format1 = &DAT_006dace0;
        FUN_004039a0(_f.format1,DAT_006e8eec + 0x82,_f.width,0);
      }
      else {
        FUN_004a61e0(&DAT_00717998,_f.val,DAT_006e8eec + 0x82,_f.width,0);
      }
      _f.sVar1 = (int)*(short *)(&DAT_006b2254 + (DAT_0069c99c * 0x10 + param_1) * 6);
      if (DAT_0069c99c == 10) {
        LoadStringA(DAT_006f7348,0x26cd,&DAT_006dace0,0xff);
        _f.format2 = &DAT_006dace0;
        sprintf(_f.local_2c,_f.format2,FUN_004568d0((byte)s_str_00718770[param_1]),_f.sVar1);
      }
      else {
        LoadStringA(DAT_006f7348,0x1ae1,&DAT_006dace0,0xff);
        _f.format3 = &DAT_006dace0;
        sprintf(_f.local_2c,_f.format3,FUN_0045b510((int)DAT_006dc7e0,DAT_0069c99c,_f.iVar2),_f.sVar1);
      }
      FUN_004039a0(_f.local_2c,DAT_006e8eec + 0xba,_f.width,0);
    }
    strcpy(_f.local_2c,FUN_0045b630(DAT_0069c994,DAT_0069c998,DAT_0069c99c,param_1,_f.local_5c));
  }
  DAT_006dd4f8 = 0x19;
  FUN_004039a0(_f.local_2c,DAT_006e8eec + 0x1e,_f.width,0);
  FUN_0044d6a0(DAT_006e8eec + 0x1e,_f.width,0x109,0x14);
}
