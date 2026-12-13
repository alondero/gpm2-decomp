// MATCH: exact
// Oracle function at virtual address 0x00416830. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned char DAT_006b756c;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8b04;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_006f734c;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_00416930(void);
int FUN_00416ce0(void);

void FUN_00416830(void)

{
  struct {
    int pp;
    int local_10;
    int local_c;
    int dead;
  } s;
  
  s.local_c = 0;
  s.local_10 = 0;
  s.dead = DAT_00713cf0;
  DAT_006b756c = (undefined1)DAT_006e8b04;
  LoadStringA(DAT_006f7348,0x1914,&DAT_006dace0,0xff);
  s.pp = (int)&DAT_006dace0;
  FUN_00405b30(s.pp,0,0,1,FUN_00416930,FUN_00416ce0);
  FUN_00405c90(2);
  for (; s.local_c < 0xd; s.local_c = s.local_c + 1) {
    if ((&DAT_0069eb3b)[s.local_c * 0xe78] != '\x02') {
      FUN_004066f0(s.local_c,DAT_006e8eec + 0x10,s.local_10 * 0x10 + 0x60,
                   DAT_006f734c + DAT_006e8eec + -0x10,s.local_10 * 0x10 + 0x71);
      s.local_10 = s.local_10 + 1;
    }
  }
  FUN_00406770(0);
}
