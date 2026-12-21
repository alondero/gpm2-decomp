// MATCH: exact
// Oracle function at virtual address 0x004569e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern unsigned int DAT_0068040c;
extern unsigned char DAT_00692f9c;
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00406e20(int param_1);
int FUN_0040d630(unsigned int param_1);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_00454760(int param_1,int param_2);
int FUN_004548b0(int param_1,int param_2);
int FUN_00456520(int param_1,int param_2);
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,int param_4,int param_5);
int FUN_0045a1d0(unsigned int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0045a3c0(void);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
undefined4 FUN_0045bae0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_00532960(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_005329d0(int param_1,int param_2,int param_3,uint param_4,uint param_5);

void FUN_004569e0(void)

{
  struct {
    undefined4 local_18;
    uint local_14;
    int local_10;
    int local_c;
    uint local_8;
  } s;
  
  switch (DAT_00715090) {
  case 0:
    FUN_0045b630(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0,&s.local_8);
    if (FUN_0045bae0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,s.local_8,1) == 0) {
      FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,DAT_0068040c,1);
    }
    else {
      DAT_006b3d28 = 1;
      if ((DAT_0057b2ee != 0) && ((DAT_0057b2e6 != 0) && (DAT_00645d02 == 5))) {
        s.local_c = DAT_0069c994 * 3 + DAT_0069c998;
        FUN_00532960(0,s.local_c,6,DAT_0069c99c,s.local_8);
      }
      else {
        if ((DAT_0057b2ee != 0) && (DAT_00645d02 == 0)) {
          s.local_c = DAT_0069c994 * 3 + DAT_0069c998;
          FUN_005329d0(0,s.local_c,0xc9,DAT_0069c99c,s.local_8);
        }
      }
    }
    FUN_00406e20(0);
    if (0xb <= DAT_0069c99c) {
      FUN_00453a20();
      FUN_004548b0(DAT_0069c99c - 0xb,1);
      FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0x191,0x19b,1);
    }
    else {
      FUN_00453b20();
      FUN_00454760(DAT_0069c99c,1);
      FUN_0045a1d0(DAT_0069c994,DAT_0069c998,0x191,0x19b,1);
    }
    FUN_0040d630(1);
    break;
  case 1:
    FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,DAT_0068040c,1);
    FUN_00406e20(0);
    break;
  case 2:
    FUN_00406e20(4);
    FUN_0045a3c0();
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      s.local_10 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      s.local_10 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (*(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + s.local_10) * 6) >= 0) {
      s.local_8 = FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0xffffffff,2);
      if (DAT_006e8ef0 == '\n') {
        s.local_14 = *(uint *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        s.local_14 = *(uint *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if (s.local_14 != (s.local_8 + 0)) {
        FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,0xffffffff,1);
        s.local_c = 0;
        while ((s.local_c < 0x10 &&
               ((byte)(&DAT_0069f16c)[(DAT_0069c994 * 0xe78 + s.local_c + 0x40000000 - 0x40000000) + DAT_0069c99c * 0x10] !=
                s.local_8))) {
          s.local_c = s.local_c + 1;
        }
        FUN_00456520(s.local_c,1);
        if (DAT_006e8ef0 == '\n') {
          s.local_18 = *(undefined4 *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          s.local_18 = *(undefined4 *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        FUN_00456dc0(DAT_0069c994,DAT_0069c998,DAT_0069c99c,s.local_18,1);
        FUN_00456520(DAT_00715090 + -3,1);
      }
    }
    break;
  }
}
