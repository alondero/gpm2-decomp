// MATCH: exact
// Oracle function at virtual address 0x0041d970. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#include <windows.h>
#undef atol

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

extern char DAT_00690a10;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715df8;
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004a6230(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4, undefined4 param_5);
int atol();

void FUN_0041d970(int param_1,int param_2)

{
  struct {
    int left;
    int baseline;
    long value;
    int width;
  } frame;
  
  frame.left = param_1 * 4 + 0x14;
  frame.baseline = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  frame.value = atol(&DAT_00690a10 + param_1 * 0x32);
  frame.width = (5 - param_1) * 6;
  switch(DAT_006e9328) {
  case 4:
    frame.value = *(long *)(&DAT_006b3d56 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
    break;
  case 5:
    frame.value = *(long *)(&DAT_006ac506 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
    break;
  case 6:
    frame.value = *(long *)(&DAT_006ad176 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4c);
    break;
  case 7:
    frame.value = *(long *)(&DAT_0069d268 + (5 - param_1) * 4 + DAT_006e8b04 * 0x4e);
    break;
  }
  DAT_006dd4f8 = 0xb;
  FUN_004a6230(&DAT_00715df8,frame.value,*(undefined4 *)(&DAT_00692f7c + param_1 * 0x40),
               *(int *)(&DAT_00692f78 + param_1 * 0x40) + 2,0);
  if ((param_2 & 2) != 0) {
    FUN_0044d670(*(undefined4 *)(&DAT_00692f74 + param_1 * 0x40),
                 *(int *)(&DAT_00692f80 + param_1 * 0x40) + -0xf,
                 *(undefined4 *)(&DAT_00692f7c + param_1 * 0x40),
                 *(int *)(&DAT_00692f80 + param_1 * 0x40) + 1);
  }
}
