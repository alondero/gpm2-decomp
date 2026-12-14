// MATCH: exact
// Oracle function at virtual address 0x0043cca0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004ab610(void);
int FUN_004ab680(void);

void FUN_0043cca0(int param_1,int param_2)

{
  struct {
    char *changed_message;
    char *changed_title;
    char *first_message;
    char *first_title;
    int initial;
  } local;
  
  local.initial = (&DAT_0069eb3b)[param_2 * 0xe78];
  if (DAT_0069f2a4 != 0) {
    LoadStringA(DAT_006f7348,0x1163,&DAT_006e8a00,0xff);
    local.first_title = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x23b2,&DAT_006dace0,0xff);
    local.first_message = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,local.first_message,local.first_title,0);
  }
  else {
    (&DAT_0069eb3b)[param_2 * 0xe78]++;

    if (2 < (byte)(&DAT_0069eb3b)[param_2 * 0xe78]) {
      (&DAT_0069eb3b)[param_2 * 0xe78] = 0;
    }
    if (FUN_004ab610() == 0) {
      (&DAT_0069eb3b)[param_2 * 0xe78] = 1;
    }
    if ((&DAT_0069eb3b)[param_2 * 0xe78] == 1) {
      if (4 < FUN_004ab610()) {
        (&DAT_0069eb3b)[param_2 * 0xe78] = 2;
      }
    }
    if ((&DAT_0069eb3b)[param_2 * 0xe78] == 2) {
      if (FUN_004ab680() >= 4) {
        (&DAT_0069eb3b)[param_2 * 0xe78] = 0;
      }
    }
    if ((&DAT_0069eb3b)[param_2 * 0xe78] == local.initial) {
      LoadStringA(DAT_006f7348,0x1163,&DAT_006e8a00,0xff);
      local.changed_title = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1162,&DAT_006dace0,0xff);
      local.changed_message = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,local.changed_message,local.changed_title,0);
    }
    else {
      FUN_004091c0((byte)(&DAT_0069eb3b)[param_2 * 0xe78] + 2,0x23f,param_1,0x10,0x10,DAT_006e8ed0);
      FUN_0044d670(0x23f,param_1,0x25d,param_1 + 0x10);
    }
  }
}
