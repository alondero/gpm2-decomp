// MATCH: exact
// Oracle function at virtual address 0x004f7d80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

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

extern int DAT_0058aa10;
extern unsigned char DAT_0058abc0[];
extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern char DAT_0058abd8;
extern char DAT_0058abdc;
extern char DAT_0058abe0;
extern char DAT_0058abe4;
extern char DAT_0058abe8;
extern char DAT_0058abec;
extern char DAT_0058abf0;
extern char DAT_0058abf4;
extern char DAT_0058abf8;
extern char DAT_0058abfc;
extern char DAT_0058ac00;
extern char DAT_0058ac04;
extern char DAT_0058ac08;
extern char DAT_0058ac0c;
extern char DAT_0058ac10;
extern char DAT_0058ac14;
extern char DAT_0058ac18;
extern char DAT_005900ea;
extern char DAT_005900fe;
extern char DAT_00590102;
extern char DAT_00590106;
extern char DAT_0059010a;
extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern char DAT_00690a10;
extern char DAT_00692f30;
extern int DAT_00692f6c;
extern char DAT_00692f70;
extern int DAT_00695ef0;
extern int DAT_00695f00;
extern int DAT_00695f04;
extern int DAT_00695f08;
extern int DAT_00695f10;
extern int DAT_00695f14;
extern int DAT_00695f18;
extern int DAT_006973c0;
extern int DAT_006b741c;
extern int DAT_006b75ec;
extern int DAT_006b75f0;
extern int DAT_006be6f0;
extern int DAT_006be6f4;
extern int DAT_006be6f8;
extern int DAT_006dd4f4;
extern int DAT_006dfa20;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7380;
extern int DAT_0071760c;
extern int DAT_00717610;
extern int _DAT_0059010a;
int memcpy();


void FUN_004f7d80(int param_1,undefined4 param_2)

{
  if (param_1 == 0) {
    *(undefined4 *)(&DAT_0058abcc + param_1 * 0x555a) = DAT_006e932c;
    *(undefined4 *)(&DAT_00590102 + param_1 * 0x555a) = DAT_0058aa10;
    *(undefined4 *)(&DAT_0059010a + param_1 * 0x555a) = DAT_006b75ec;
    *(undefined4 *)(&DAT_00590106 + param_1 * 0x555a) = DAT_006dfa20;
  }
  else {
    *(undefined4 *)((int)&DAT_0058abcc + param_1 * 0x555a) = param_2;
    *(undefined4 *)((int)&DAT_00590106 + param_1 * 0x555a) = DAT_006f7380;
    *(undefined4 *)((int)&DAT_00590102 + param_1 * 0x555a) = DAT_006dd4f4;
    *(undefined4 *)(&DAT_0059010a + param_1 * 0x555a) = DAT_006b75f0;
  }
  *(undefined4 *)(&DAT_0058abc8 + param_1 * 0x555a) = 1;
  *(undefined4 *)(&DAT_0058abd8 + param_1 * 0x555a) = DAT_006909fc;
  *(undefined4 *)(&DAT_0058abdc + param_1 * 0x555a) = DAT_006b741c;
  *(undefined4 *)((int)&DAT_0058abe0 + param_1 * 0x555a) = DAT_00695f00;
  *(undefined4 *)(&DAT_0058abe4 + param_1 * 0x555a) = DAT_00695f04;
  *(undefined4 *)(&DAT_0058abe8 + param_1 * 0x555a) = DAT_00695f08;
  *(undefined4 *)(&DAT_0058abec + param_1 * 0x555a) = DAT_006be6f0;
  *(undefined4 *)(&DAT_0058abf0 + param_1 * 0x555a) = DAT_006be6f4;
  *(undefined4 *)(&DAT_0058abf4 + param_1 * 0x555a) = DAT_006be6f8;
  *(undefined4 *)(&DAT_0058abf8 + param_1 * 0x555a) = DAT_0071760c;
  *(undefined4 *)(&DAT_0058abfc + param_1 * 0x555a) = DAT_00695f14;
  *(undefined4 *)(&DAT_0058ac00 + param_1 * 0x555a) = DAT_00717610;
  *(undefined4 *)(&DAT_0058ac04 + param_1 * 0x555a) = DAT_00690a00;
  *(undefined4 *)(&DAT_0058ac08 + param_1 * 0x555a) = DAT_006973c0;
  *(undefined4 *)(&DAT_0058ac0c + param_1 * 0x555a) = DAT_00695f10;
  *(undefined4 *)(&DAT_0058ac10 + param_1 * 0x555a) = DAT_00695f18;
  *(undefined4 *)(&DAT_0058ac14 + param_1 * 0x555a) = DAT_00690a08;
  *(undefined4 *)(&DAT_0058ac18 + param_1 * 0x555a) = DAT_00695ef0;
  *(int *)(&DAT_005900fe + param_1 * 0x555a) = (int)DAT_006e8ef0;
  memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x5c),(int)&DAT_00692f70,0x2f80);
  memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x2fdc),(int)&DAT_00692f30,0x32);
  memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x300e),(int)&DAT_00690a10,0x251c);
  *(undefined4 *)(&DAT_005900ea + param_1 * 0x555a) = DAT_00692f6c;
}
