// MATCH: exact
// Oracle function at virtual address 0x004ea070. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern int DAT_0069c994;
extern int DAT_0069c998[];
extern int DAT_0069c99c[];
extern unsigned char DAT_0069cf0c;
extern char DAT_0069e0f0;
extern short DAT_0069eb24;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb5c;
extern char DAT_006adb6d;
extern int DAT_006b7430;
extern unsigned int DAT_006b7434;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716120;
extern char DAT_0071b0c8;
extern char DAT_0071b0d4;
extern char DAT_0071b0d8;
extern char DAT_0071b0dc;
extern char DAT_0071b0e0;
extern char s___2d__0071b0cc[];
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_00407d40();
undefined * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int sprintf();
int strcpy();

void FUN_004ea070(void)

{
#pragma pack(push, 1)
  struct {
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int rowcount;
    int row;
    int y;
    int same;
    int xconst;
    unsigned char temp;
    unsigned char pad[3];
    int dead;
    int position;
    char text [100];
    uint local_c;
    int local_8;
  } fr;
#pragma pack(pop)
  
  fr.rowcount = 0;
  fr.same = 0;
  if (DAT_0069cf0c == 0x10) {
    FUN_0040bd30(0x3b);
  }
  else {
    FUN_0040bd30(0x53);
  }
  DAT_006dd4f8 = 0xb;
  if (DAT_0069c994 == 0) {
    LoadStringA(DAT_006f7348,0x1bbf,&DAT_006dace0,0xff);
    fr.slot0 = &DAT_006dace0;
    sprintf(fr.text,fr.slot0,(int)DAT_00716120);
  }
  else {
    LoadStringA(DAT_006f7348,0x1bc0,&DAT_006dace0,0xff);
    fr.slot1 = &DAT_006dace0;
    sprintf(fr.text,fr.slot1,(int)DAT_00716120);
  }
  FUN_0040d810(fr.text,0x27,0x37,10,0,0);
  FUN_0040d810(fr.text,0x25,0x35,0xe0,0,0);
  fr.xconst = 0x41;
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1b99,&DAT_006dace0,0xff);
  fr.slot2 = &DAT_006dace0;
  FUN_004039a0(fr.slot2,fr.xconst,100,0);
  LoadStringA(DAT_006f7348,0x1b9a,&DAT_006dace0,0xff);
  fr.slot3 = &DAT_006dace0;
  FUN_004039a0(fr.slot3,0xc9,100,0);
  if (DAT_0069c994 == 0) {
    LoadStringA(DAT_006f7348,0x1bc1,&DAT_006dace0,0xff);
    fr.slot4 = &DAT_006dace0;
    FUN_00403d00(fr.slot4,0x1b6,0x5e,0);
  }
  else {
    LoadStringA(DAT_006f7348,0x1bc2,&DAT_006dace0,0xff);
    fr.slot5 = &DAT_006dace0;
    FUN_00403d00(fr.slot5,0x1b6,0x5e,0);
  }
  DAT_006dd4f8 = 0xb;
  for (fr.row = 1; fr.row < (int)(DAT_0069cf0c + 1); fr.row = fr.row + 1) {
    sprintf(fr.text,&DAT_0071b0c8,fr.row);
    FUN_004039a0(fr.text,(fr.row * 0x10 + 0x137) - FUN_00407d40(fr.text,0),0x6a,0);
  }
  for (fr.row = DAT_0069c998[0]; (fr.row < DAT_0069c998[0] + 0x10) && (DAT_0069c99c[0] > fr.row);
      fr.row = fr.row + 1) {
    fr.local_c = (uint)*(ushort *)(&DAT_006b7430 + fr.row);
    fr.position = (uint)(unsigned short)((uint)(&DAT_006b7430)[fr.row] >> 0x10);
    fr.y = fr.rowcount * 0x10 + 0x78;
    if ((fr.same == 0) || (fr.row == (DAT_0069c998[0] + 0))) {
      sprintf(fr.text,s___2d__0071b0cc,fr.position + 1);
    }
    else {
      strcpy(fr.text,&DAT_0071b0d4);
    }
    fr.same = (uint)(unsigned short)((&DAT_006b7434)[fr.row] >> 0x10) == fr.position;
    if (((byte)(&DAT_006adb21)[fr.local_c * 0xae] < 0xe) &&
       ((&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[fr.local_c * 0xae] * 0xe78] == '\x01')) {
      DAT_006dd4f8 = 0xdc;
    }
    else {
      DAT_006dd4f8 = 0xb;
    }
    FUN_004039a0(fr.text,fr.xconst,fr.y,0);
    FUN_004039a0(FUN_004087b0(fr.local_c),fr.xconst + 0x16,fr.y,0);
    FUN_004039a0(&DAT_0069e0f0 +
                 (uint)(byte)(&DAT_0069eb30)[(uint)(byte)(&DAT_006adb21)[fr.local_c * 0xae] * 0xe78] *
                 0x14,0xc9,fr.y,0);
    for (fr.dead = 0, fr.local_8 = 0; fr.local_8 < (int)(uint)DAT_0069cf0c; fr.local_8 = fr.local_8 + 1) {
      if ((int)DAT_0069eb24 <= fr.local_8) {
        strcpy(fr.text,&DAT_0071b0d8);
      }
      else {
        if (DAT_0069c994 == 0) {
          fr.temp = (&DAT_006adb6d)[fr.local_8 + fr.local_c * 0xae];
        }
        else {
          fr.temp = (&DAT_006adb5c)[fr.local_8 + fr.local_c * 0xae] + 1;
        }
        sprintf(fr.text,&DAT_0071b0dc,(uint)fr.temp);
        fr.temp = (&DAT_006adb5c)[fr.local_8 + fr.local_c * 0xae] + 1;
        if ((fr.temp == 0) || (fr.temp == 0x100)) {
          strcpy(fr.text,&DAT_0071b0e0);
        }
      }
      FUN_004039a0(fr.text,(fr.local_8 * 0x10 + 0x147) - FUN_00407d40(fr.text,0),fr.y,0);
    }
    fr.rowcount = fr.rowcount + 1;
  }
}
