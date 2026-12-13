// MATCH: exact
// Oracle function at virtual address 0x004a18f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define memset memset_hidden
#include <windows.h>
#undef memcpy
#undef memset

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
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
int FUN_004a1850(void);
undefined4 FUN_004c3230(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
int FUN_00520490(undefined4 param_1,int param_2);
int memcpy();
int memset();

void FUN_004a18f0(int param_1)

{
  int sVar1;
  undefined4 local_c;
  
  local_c = FUN_004c3230(0,(int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                         (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                         (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8),0,
                         (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                         (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                         (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
  if (DAT_0066dc37 == '\x05') {
    sVar1 = 2;
  }
  else {
    sVar1 = 0;
  }
  if (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) <= sVar1) {
    local_c = 0;
  }
  if (local_c == 1) {
    memcpy((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x19a),
           (void *)(param_1 * 0x606 + DAT_00638ba8 + 0x82),0x118);
    memcpy((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x3ca),
           (void *)(param_1 * 0x606 + DAT_00638ba8 + 0x2b2),0x118);
  }
  if (((DAT_0066e508 & 8) != 0) && (2 < *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))) {
    FUN_00520490(local_c,param_1);
  }
  *(undefined2 *)(param_1 * 0x606 + 0x80 + DAT_00638ba8) = 0;
  memset((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x82),0,0x118);
  memset((void *)(param_1 * 0x606 + DAT_00638ba8 + 0x2b2),0,4);
  if (((DAT_0066e508 & 7) != 3) && (DAT_00645d00 == param_1)) {
    FUN_004a1850();
  }
}
