// MATCH: exact
// Oracle function at virtual address 0x00456520. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern char DAT_0069ced4;
extern char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b2254;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern char DAT_00717818;
extern char s__d____0071781c[];
extern char s_str_00718770[];
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004568d0(int param_1);
int FUN_0045b510(int param_1,int param_2,int param_3);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
undefined * FUN_004a63f0(undefined4 param_1,undefined4 param_2);
int sprintf();
int strcpy();

void FUN_00456520(int param_1,int param_2)

{
  struct frame {
    int cached_385_else;
    int cached_12e0;
    int cached_385_if;
    int cached_384;
    int merged_temp;
    uint uVar1;
    int table_value;
    char local_60 [40];
    uint local_38;
    char *local_34;
    undefined4 local_30;
    char local_2c [40];
  } f;
  
  if (param_2 != 0) {
    FUN_00409ad0(DAT_006e8eec + 0x14,((param_1 * 0x12 + 0x32) | 0) + DAT_006be744,0x118,0x12,0x700);
  }
  _asm movsx eax, word ptr DAT_006dc7e0
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm shl eax, 2
  _asm add eax, dword ptr [ebp + 8]
  _asm mov ecx, dword ptr DAT_0069c99c
  _asm shl ecx, 4
  _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
  _asm and eax, 0xff
  _asm mov dword ptr [ebp - 0x64], eax
  if (f.uVar1 != 0x10) {
    f.local_34 = (char *)FUN_0045b630(DAT_0069c994,DAT_0069c998,DAT_0069c99c,f.uVar1,&f.local_38);
    if (*f.local_34 != '-') {
      f.table_value = *(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + 0 + f.uVar1) * 6);
      if (f.table_value == 0) {
        LoadStringA(DAT_006f7348,900,&DAT_006dace0,0xff);
        f.cached_384 = (int)&DAT_006dace0;
        strcpy(f.local_60,(char *)f.cached_384);
      }
      else {
        strcpy(f.local_60,(char *)FUN_004a63f0(&DAT_00717818,f.table_value));
      }
      if (*(char *)((int)&DAT_0069ced4 + DAT_0069c99c) < param_1) {
        f.local_30 = 100;
      }
      else {
        f.local_30 = 0xb;
      }
      if (f.uVar1 == f.local_38) {
        f.local_30 = 0xdc;
      }
      FUN_00406de0(f.local_34,0x14,param_1 * 0x12 + 0x32,0,f.local_30);
      if (DAT_0069c99c == 10) {
        LoadStringA(DAT_006f7348,0x385,&DAT_006dace0,0xff);
        f.cached_385_if = (int)&DAT_006dace0;
        sprintf(f.local_2c,(char *)f.cached_385_if,
                (int)*(short *)(&DAT_006b2254 + (DAT_0069c99c * 0x10 + 0 + f.uVar1) * 6));
        FUN_00406de0(f.local_2c,0xe6,param_1 * 0x12 + 0x32,0,f.local_30);
        FUN_00406de0(f.local_60,0x6e,param_1 * 0x12 + 0x32,0,f.local_30);
        LoadStringA(DAT_006f7348,0x12e0,&DAT_006dace0,0xff);
        f.cached_12e0 = (int)&DAT_006dace0;
        sprintf(f.local_2c,(char *)f.cached_12e0,FUN_004568d0((uint)(byte)s_str_00718770[param_1]));
        FUN_00406de0(f.local_2c,0xaa,param_1 * 0x12 + 0x32,0,f.local_30);
      }
      else {
        LoadStringA(DAT_006f7348,0x385,&DAT_006dace0,0xff);
        f.cached_385_else = (int)&DAT_006dace0;
        sprintf(f.local_2c,(char *)f.cached_385_else,
                (int)*(short *)(&DAT_006b2254 + (DAT_0069c99c * 0x10 + 0 + f.uVar1) * 6));
        FUN_00406de0(f.local_2c,0x104,param_1 * 0x12 + 0x32,0,f.local_30);
        FUN_00406de0(f.local_60,0x82,param_1 * 0x12 + 0x32,0,f.local_30);
        f.merged_temp = FUN_0045b510(DAT_0069c994,DAT_0069c99c,param_1);
        sprintf(f.local_2c,s__d____0071781c,f.merged_temp);
        FUN_00406de0(f.local_2c,200,param_1 * 0x12 + 0x32,0,f.local_30);
      }
    }
  }
  if (param_2 != 0) {
    FUN_0044d6a0(DAT_006e8eec + 0x14,((param_1 * 0x12 + 0x32) | 0) + DAT_006be744,0x118,0x12);
  }
}
