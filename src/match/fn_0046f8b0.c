// MATCH: exact
// Oracle function at virtual address 0x0046f8b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_006803a0;
extern int DAT_006803a4;
extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006803b0;
extern int DAT_006803b4;
extern int DAT_006803b8;
extern int DAT_006803bc;
extern int DAT_006803c4;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern unsigned char DAT_006803d0;
extern int DAT_006be730;
extern unsigned char DAT_006e89ef;
extern unsigned char DAT_006e8ef0;
int FUN_00470100(void);
int strcpy();

void FUN_0046f8b0(unsigned int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,undefined4 param_6,char *param_7,uint param_8)

{
  DAT_006803a0 = param_1;
  DAT_006803a4 = param_2;
  DAT_006803a8 = param_3;
  DAT_006803ac = param_4;
  DAT_006803b0 = DAT_006803a0 + 5;
  DAT_006803b4 = param_5;
  DAT_006803bc = param_6;
  DAT_006803c8 = 0;
  DAT_006e89ef = DAT_006e8ef0;
  DAT_006e8ef0 = 0xc;
  strcpy(&DAT_006803d0,param_7);
  DAT_006803b8 = param_7;
  DAT_006803c4 = param_8 | 0x10;
  DAT_006803c8 = 1;
  DAT_006be730 = DAT_006803a8;
  FUN_00470100();
  DAT_006803c9 = 1;
}
