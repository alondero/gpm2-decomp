// MATCH: exact
// Oracle function at virtual address 0x00452030. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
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

extern short DAT_00645d02;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short DAT_00716120;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
int FUN_00450ad0(void);
int FUN_00452980(void);
int FUN_00452cb0(void);
int FUN_0046f7d0(int param_1,int param_2);
int FUN_004c3df0(void);
int FUN_004ef350();
int FUN_00504890();
int sprintf();

void FUN_00452030(void)

{
#pragma pack(push, 1)
  struct {
    char * text;
    char * caption;
    char * format2;
    char * format1;
    char local_d0 [200];
    int local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_8 = 1;
  switch(DAT_00717610) {
  case 0xffffffff:
    FUN_0046f7d0(5,6);
    _f.local_8 = 0;
    break;
  case 0:
    if (DAT_00645d02 == 10) {
    }
    else {
      FUN_00409dc0(0);
    }
    _f.local_8 = 0;
    break;
  case 1:
    FUN_00452980();
    _f.local_8 = 0;
    break;
  case 2:
    if ((byte)(&DAT_0069eb38)[DAT_006dc7e0 * 0xe78] < 0x10) {
      LoadStringA(DAT_006f7348,0x2220,&DAT_006dace0,0xff);
      _f.format1 = &DAT_006dace0;
      sprintf(_f.local_d0,_f.format1,DAT_00716120 + 1);
      LoadStringA(DAT_006f7348,0x2221,&DAT_006dace0,0xff);
      _f.format2 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.local_d0,_f.format2,0);
      return;
    }
    FUN_00452cb0();
    _f.local_8 = 0;
    break;
  case 3:
    _f.local_8 = 0;
    if ((&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] == '\0') {
      LoadStringA(DAT_006f7348,0x1784,&DAT_006e8a00,0xff);
      _f.caption = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x92d,&DAT_006dace0,0xff);
      _f.text = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.text,_f.caption,0);
      FUN_00504890((int)DAT_006dc7e0,8,0xe);
      (&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] = 1;
      (&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] = 0xe;
    }
    if (DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else {
      FUN_004ef350();
    }
    break;
  default:
    FUN_00450ad0();
    _f.local_8 = 0;
    break;
  }
  if (_f.local_8 == 1) {
    FUN_0044ead0(0);
  }
}
