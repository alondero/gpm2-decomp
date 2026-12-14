// MATCH: exact
// Oracle function at virtual address 0x0041d550. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atol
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

extern char DAT_00690a10;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern char DAT_00715de8;
extern char DAT_00715dec;
extern char DAT_00715df0;
extern char DAT_00715df4;
int FUN_00412b30(void);
int FUN_0041b640(void);
int FUN_0041dcd0(byte param_1);
int FUN_0041e2a0(void);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int atol();
int sprintf();

void FUN_0041d550(int param_1)

{
  int local_8;
  
  local_8 = 1;
  switch(DAT_006e9328) {
  case 4:
    if (param_1 != 0) {
      for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
        *(long *)(&DAT_006b3d56 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
      }
      FUN_00412b30();
    }
    for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
      sprintf(&DAT_00690a10 + local_8 * 0x32,&DAT_00715de8,
              *(undefined4 *)(&DAT_006b3d56 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
    }
    FUN_0041e2a0();
    FUN_0041b640();
    FUN_0044d670(0xe1,0x112,0x110,0x11f);
    FUN_0041dcd0(2);
    break;
  case 5:
    if (param_1 != 0) {
      for (; local_8 < 6; local_8 = local_8 + 1) {
        *(long *)(&DAT_006ac506 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
      }
      FUN_00412b30();
    }
    for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
      sprintf(&DAT_00690a10 + local_8 * 0x32,&DAT_00715dec,
              *(undefined4 *)(&DAT_006ac506 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
    }
    FUN_0041e2a0();
    FUN_0041b640();
    FUN_0044d670(0xe1,0x112,0x110,0x11f);
    FUN_0041dcd0(2);
    break;
  case 6:
    if (param_1 != 0) {
      for (; local_8 < 6; local_8 = local_8 + 1) {
        *(long *)(&DAT_006ad176 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c) = atol(&DAT_00690a10 + local_8 * 0x32);
      }
      FUN_00412b30();
    }
    for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
      sprintf(&DAT_00690a10 + local_8 * 0x32,&DAT_00715df0,
              *(undefined4 *)(&DAT_006ad176 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4c));
    }
    FUN_0041e2a0();
    FUN_0041b640();
    FUN_0044d670(0xe1,0x112,0x110,0x11f);
    FUN_0041dcd0(2);
    break;
  case 7:
    if (param_1 != 0) {
      for (; local_8 < 6; local_8 = local_8 + 1) {
        *(long *)(&DAT_0069d268 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4e) = atol(&DAT_00690a10 + local_8 * 0x32);
      }
      FUN_00412b30();
    }
    for (local_8 = 1; local_8 < 6; local_8 = local_8 + 1) {
      sprintf(&DAT_00690a10 + local_8 * 0x32,&DAT_00715df4,
              *(undefined4 *)(&DAT_0069d268 + (5 - local_8) * 4 + DAT_006e8b04 * 0x4e));
    }
    FUN_0041e2a0();
    FUN_0041b640();
    FUN_0044d670(0xe1,0x112,0x110,0x11f);
    FUN_0041dcd0(2);
    break;
  }
}
