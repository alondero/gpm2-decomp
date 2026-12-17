// MATCH: exact
// Oracle function at virtual address 0x00460f80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f9c;
extern int DAT_0069c994;
extern unsigned char DAT_0069eb5a;
extern char DAT_0069eb60;
extern char DAT_0069f4ec;
extern char DAT_006b3d28;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_00717680;
void FUN_00406770(int param_1);
void FUN_00406e20(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_00460c70(void);
void FUN_00475390(undefined4 param_1,int param_2,int param_3);
char * FUN_004a6370(int param_1);
int sprintf();

void FUN_00460f80(void)

{
  struct {
    int caption;
    int format;
    int entity;
    int low_format;
    int low_entity;
    int zero;
    char text[200];
  } f;

  f.zero = 0;
  switch (DAT_00715090) {
  case 0:
    FUN_00406e20(0);
    break;
  default:
    if (DAT_006e8ef0 == '\n') {
      DAT_0069c994 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      DAT_0069c994 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    FUN_00406770(0);
    break;
  case 1:
    if (*(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78) <
        *(uint *)(&DAT_00717680 + DAT_0069c994 * 4)) {
      LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
      f.low_entity = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2419,&DAT_006dace0,0xff);
      f.low_format = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.low_format,f.low_entity,0);
    }
    else {
      LoadStringA(DAT_006f7348,DAT_0069c994 + 0x1cca,&DAT_006e8a00,0xff);
      f.entity = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1cd5,&DAT_006dace0,0xff);
      f.format = (int)&DAT_006dace0;
      sprintf(f.text,f.format,f.entity,
              FUN_004a6370(*(int *)(&DAT_00717680 + DAT_0069c994 * 4)),&DAT_006e8a00);
      LoadStringA(DAT_006f7348,0x1cd4,&DAT_006dace0,0xff);
      f.caption = (int)&DAT_006dace0;
      if (FUN_0044d760(DAT_006e932c,f.text,f.caption,4) == 6) {
        FUN_00475390((int)DAT_006dc7e0,0x1b,*(int *)(&DAT_00717680 + DAT_0069c994 * 4));
        if (*(int *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78) != 0) {
          (&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] = 1;
          (&DAT_0069eb60)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] = 0x10;
          DAT_006b3d28 = 1;
        }
        FUN_00406e20(4);
        if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + DAT_0069c994] == '\x01') {
          FUN_00450010(DAT_0069c994 + 4);
        }
        FUN_0044ead0(4);
        FUN_00460c70();
      }
    }
    break;
  }
}
