// MATCH: exact
// Oracle function at virtual address 0x004f28d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr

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

extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb50;
extern char DAT_0069eb52;
extern char DAT_0069eb54;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dfa30;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_0071b2e4;
undefined4 FUN_00407a50(int param_1,int param_2);
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450ad0(void);
char *FUN_004a6370(int param_1);
int FUN_004c3df0(void);
int FUN_004f2e30(undefined4 param_1);
void FUN_00504890(int param_1,int param_2,int param_3,int param_4);
int sprintf();
int strcat();
int strchr();

void FUN_004f28d0(void)

{
  struct {
    char *prompt_format;
    char *name_format;
    char *cost_format;
    int value;
    char text[100];
    int cost;
  } frame;
  
  switch (DAT_00717610) {
  case 0:
    if (DAT_00645d02 != 10) {
      FUN_00409dc0(0);
    }
    break;
  case 1:
    if (DAT_00645d02 == 10) {
      FUN_004c3df0();
    }
    else {
      FUN_0040b0a0();
    }
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      frame.value = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      frame.value = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    if (frame.value < 100) {
      if (DAT_006e8ef0 == '\n') {
        DAT_0069c998 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        DAT_0069c998 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if (DAT_0069c998 == 5) {
        if ((byte)(&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] != 5) {
          frame.cost = (uint)(byte)(&DAT_0069eb52)[DAT_006dc7e0 * 0xe78] *
                       *(int *)(&DAT_0069eb54 + DAT_006dc7e0 * 0xe78);
          if (frame.cost != 0) {
            if (0 < (byte)(&DAT_0069eb52)[DAT_006dc7e0 * 0xe78]) {
              LoadStringA(DAT_006f7348,0x22f0,&DAT_006dace0,0xff);
              frame.cost_format = &DAT_006dace0;
              sprintf(frame.text,frame.cost_format,FUN_004a6370(frame.cost),
                      &DAT_006dfa30 + (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78] * 0x24);
              strcat(frame.text,&DAT_0071b2e4);
              LoadStringA(DAT_006f7348,0x22ef,&DAT_006dace0,0xff);
              frame.name_format = &DAT_006dace0;
              sprintf(strchr(frame.text,0),frame.name_format,
                      &DAT_006dfa30 + (uint)(byte)(&DAT_0069eb50)[DAT_0069c994 * 0xe78] * 0x24);
              LoadStringA(DAT_006f7348,0x2221,&DAT_006dace0,0xff);
              frame.prompt_format = &DAT_006dace0;
              if (FUN_0044d760(DAT_006e932c,frame.text,frame.prompt_format,1) == 2) {
                return;
              }
              else {
                FUN_00407a50((int)DAT_006dc7e0,-frame.cost);
                FUN_00504890((int)DAT_006dc7e0,4,5,0);
              }
            }
          }
        }
        (&DAT_0069eb50)[DAT_006dc7e0 * 0xe78] = 5;
        FUN_0044ead0(0);
      }
      else {
        FUN_004f2e30(4);
      }
    }
    else {
      FUN_00450ad0();
    }
    break;
  }
}
