// MATCH: exact
// Oracle function at virtual address 0x004f6880. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern char s_racepan2_pcx_0071b358[];
extern char s_racepan2_pcx_0071b368[];
int FUN_00407550(void);
undefined4 FUN_00411de0(LPCSTR param_1,int param_2,int param_3,int param_4,int param_5,uint param_6);
int FUN_004126e0(void);
int FUN_0044ead0(undefined4 param_1);
int FUN_004a1450(void);
int FUN_004a1880(void);
int FUN_004f69f0(void);
int FUN_004f6ac0(void);
int FUN_004f6ce0(void);
undefined4 FUN_004f78a0(int param_1,undefined4 param_2,char *param_3,uint param_4,undefined4 param_5, undefined4 param_6,undefined4 param_7);
int FUN_00532960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);

void FUN_004f6880(void)

{
  struct {
    int cache_second;
    int cache_first;
    int first[4];
    int second[4];
  } f;

  f.first[0] = 0x80000000;
  f.first[1] = 0x80000000;
  f.first[2] = 0x13a;
  f.first[3] = 0xe2;
  f.second[0] = 0x80000000;
  f.second[1] = 0x80000000;
  f.second[2] = 0x13a;
  f.second[3] = 0xe2;
  LoadStringA(DAT_006f7348,0x25ef,&DAT_006dace0,0xff);
  f.cache_first = (int)&DAT_006dace0;
  if (FUN_004f78a0(3,f.first,f.cache_first,0x24,FUN_004f69f0,FUN_00407550,0) != 0) {
    FUN_00532960(0,0,0xc,1,DAT_0057b2e6);
    FUN_00411de0(s_racepan2_pcx_0071b358,0,0,0x280,0x1cc,0x14);
    FUN_004a1880();
    FUN_004126e0();
    FUN_0044ead0(0);
  }
  LoadStringA(DAT_006f7348,0x25f0,&DAT_006dace0,0xff);
  f.cache_second = (int)&DAT_006dace0;
  if (FUN_004f78a0(7,f.second,f.cache_second,0x24,FUN_004f6ac0,FUN_00407550,0) != 0) {
    FUN_00532960(0,0,0xc,5,DAT_0057b2e6);
    FUN_00411de0(s_racepan2_pcx_0071b368,0,0,0x280,0x1cc,0x14);
    FUN_004a1450();
    FUN_004f6ce0();
    FUN_004126e0();
    FUN_0044ead0(0);
  }
}
