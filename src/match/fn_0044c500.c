// MATCH: exact
// Oracle function at virtual address 0x0044c500. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_006dd3f0;
extern unsigned int DAT_00715090;
extern unsigned char DAT_00717490;
extern char s__s_SaveGame_GPS_00717494[];
int FUN_00406770(byte param_1);
int FUN_00406e20(byte param_1);
int FUN_0043b8a0(void);
int FUN_0044c620();
int FUN_004ac150(int param_1,char *param_2);
undefined4 FUN_00504ca0(void);
int FUN_005068a0(undefined4 param_1,LPCSTR param_2,undefined1 param_3);
int FUN_00506b90(undefined4 param_1,uint param_2,undefined4 *param_3,int param_4);
int FUN_00507c60(void);
int sprintf();

void FUN_0044c500(void)

{
  struct frame {
    int values[4];
    undefined4 command;
    int unused;
    char text[100];
  } f;
  
  switch (DAT_00715090) {
  case 0:
    FUN_00507c60();
    f.command = 2;
    f.values[0] = DAT_0069c994;
    FUN_00506b90(0xfc,0,f.values,(void *)FUN_0044c620);
    break;
  case 1:
    FUN_00406e20(4);
    FUN_00504ca0();
    FUN_0043b8a0();
    break;
  case 2:
    if (((FUN_004ac150(8,&DAT_00717490) == 0) && (DAT_0057b2ee != 0)) && (DAT_0057b2e6 == 0)) {
      sprintf(f.text,s__s_SaveGame_GPS_00717494,&DAT_006dd3f0);
      FUN_004ac150(1,f.text);
      FUN_005068a0(0xfe,f.text,0x20);
    }
    break;
  default:
    DAT_0069c994 = DAT_00715090 + -3;
    FUN_00406770(0);
    break;
  }
}
