// MATCH: exact
// Oracle function at virtual address 0x0040e6e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned short DAT_006b4754;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_per_grp_pcx_0071597c[];
extern char s_td_pman_pcx_00715988[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1,int param_2);

void FUN_0040e6e0(void)

{
  struct {
    char *slot3;
    char *slot4;
    char *slot2;
    char *slot1;
    char *slot0;
  } s;
  
  FUN_00411d80(s_per_grp_pcx_0071597c,0x34);
  FUN_00411d80(s_td_pman_pcx_00715988,0x34);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x12c3,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_004039a0(s.slot0,0x127,0x113,0);
  LoadStringA(DAT_006f7348,0x12c4,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_004039a0(s.slot1,0x127,0x122,0);
  LoadStringA(DAT_006f7348,0x12c5,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,0x127,0x131,0);
  if (FUN_004112e0() != 0) {
    DAT_006dd4f8 = 0x8e;
  }
  else {
    DAT_006dd4f8 = 100;
  }
  if ((DAT_006b4754 & 8) != 0) {
    LoadStringA(DAT_006f7348,0x23fb,&DAT_006dace0,0xff);
    s.slot4 = &DAT_006dace0;
    FUN_004039a0(s.slot4,0x127,0x145,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x23fc,&DAT_006dace0,0xff);
    s.slot3 = &DAT_006dace0;
    FUN_004039a0(s.slot3,0x127,0x145,0);
  }
}
