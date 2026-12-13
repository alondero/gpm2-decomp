// MATCH: exact
// Oracle function at virtual address 0x00448020. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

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

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_006f7390;
extern char DAT_00716258;
extern char DAT_0071625a;
extern unsigned char DAT_00717340;
extern unsigned char DAT_00717348;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);

void FUN_00448020(void)

{
  struct {
    int cc;
    int ss;
    int ff;
    int first;
    int counter;
    int values[6];
  } local_2c;
  
  local_2c.values[0] = 0;
  local_2c.values[1] = 0;
  local_2c.values[2] = 0;
  local_2c.values[3] = 0;
  local_2c.values[4] = 0;
  local_2c.values[5] = 0;
  local_2c.counter = 0;
  if (DAT_00716258 == 0) {
    local_2c.values[1] = 1;
  }
  else {
    local_2c.values[0] = 1;
  }
  for (; local_2c.counter < 2; local_2c.counter = local_2c.counter + 1) {
    if (local_2c.values[local_2c.counter] == 1) {
      FUN_004091c0(1,DAT_006e8eec + 0x11,local_2c.counter * 0x19 + 0x46 + DAT_006be744,0x14,0x14,
                   &DAT_006f7390);
    }
    else {
      FUN_004091c0(0,DAT_006e8eec + 0x11,local_2c.counter * 0x19 + 0x46 + DAT_006be744,0x14,0x14,
                   &DAT_006f7390);
      if (local_2c.counter < 1) {
        FUN_00406de0(&DAT_00717340,0x8c,local_2c.counter * 0x19 + 0x46,0,0xb);
      }
    }
    LoadStringA(DAT_006f7348,local_2c.counter + 0x853,&DAT_006dace0,0xff);
    local_2c.first = (int)&DAT_006dace0;
    FUN_00406de0(local_2c.first,0x2d,local_2c.counter * 0x19 + 0x46,0,0xb);
  }
  if (DAT_0071625a == 0) {
    local_2c.values[4] = 1;
  }
  else {
    local_2c.values[3] = 1;
  }
  for (local_2c.counter = 0; local_2c.counter < 2; local_2c.counter = local_2c.counter + 1) {
    if (local_2c.values[local_2c.counter + 3] == 1) {
      FUN_004091c0(1,DAT_006e8eec + 0xe6,local_2c.counter * 0x19 + 0x46 + DAT_006be744,0x14,0x14,
                   &DAT_006f7390);
    }
    else {
      FUN_004091c0(0,DAT_006e8eec + 0xe6,local_2c.counter * 0x19 + 0x46 + DAT_006be744,0x14,0x14,
                   &DAT_006f7390);
      if (local_2c.counter < 1) {
        FUN_00406de0(&DAT_00717348,0x163,local_2c.counter * 0x19 + 0x46,0,0xb);
      }
    }
    LoadStringA(DAT_006f7348,local_2c.counter + 0x856,&DAT_006dace0,0xff);
    local_2c.ff = (int)&DAT_006dace0;
    FUN_00406de0(local_2c.ff,0xff,local_2c.counter * 0x19 + 0x46,0,0xb);
  }
  LoadStringA(DAT_006f7348,0x127b,&DAT_006dace0,0xff);
  local_2c.ss = (int)&DAT_006dace0;
  FUN_00406de0(local_2c.ss,0x32,0x23,0,100);
  LoadStringA(DAT_006f7348,0x127c,&DAT_006dace0,0xff);
  local_2c.cc = (int)&DAT_006dace0;
  FUN_00406de0(local_2c.cc,0x10e,0x23,0,100);
}
