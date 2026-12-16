// MATCH: exact
// Oracle function at virtual address 0x004da3c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005beb92;
extern char DAT_005beb96;
extern int DAT_0069c99c;
extern char DAT_0069eb31;
extern unsigned char DAT_0069ec14;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
undefined * FUN_004a6370(undefined4 param_1);
int sprintf();

void FUN_004da3c0(int param_1)

{
  struct frame {
    char *slot23;
    char *slot22;
    char *slot21;
    char *slot20;
    char *slot19;
    char *slot18;
    char *slot17;
    char *slot16;
    char *slot15;
    char *slot14;
    char *slot13;
    char *slot12;
    char *slot11;
    char *slot10;
    char *slot9;
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int row;
    undefined1 short_name[32];
    int line;
    undefined4 x;
    char text[252];
    int base;
  } f;
  
  f.x = 0x78;
  f.line = 0x7c;
  LoadStringA(DAT_006f7348,0xc09,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  sprintf(f.text,f.slot0);
  FUN_004039a0(f.text,0x78,0x57,0);
  LoadStringA(DAT_006f7348,0xfe8,&DAT_006dace0,0xff);
  f.slot1 = &DAT_006dace0;
  sprintf(f.text,f.slot1,FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]],
                                          f.short_name));
  FUN_004039a0(f.text,0x78,f.line,0);
  f.line = f.line + 0x10;
  if (*(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) == 0) {
    LoadStringA(DAT_006f7348,0xc08,&DAT_006dace0,0xff);
    f.slot2 = &DAT_006dace0;
    FUN_004039a0(f.slot2,0x78,100,0);
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc0a,&DAT_006dace0,0xff);
    f.slot3 = &DAT_006dace0;
    FUN_004039a0(f.slot3,0x78,f.line,0);
    LoadStringA(DAT_006f7348,0xc0b,&DAT_006dace0,0xff);
    f.slot4 = &DAT_006dace0;
    sprintf(f.text,f.slot4,FUN_004087b0(*(undefined4 *)(&DAT_005beb92 + (&DAT_0069c99c)[0] * 0x2a + param_1 * 0xb7c)));
    f.line = f.line + 0x10;
    FUN_004039a0(f.text,0x78,f.line,0);
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc0d,&DAT_006dace0,0xff);
    f.slot5 = &DAT_006dace0;
    FUN_004039a0(f.slot5,0x78,f.line,0);
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc0e,&DAT_006dace0,0xff);
    f.slot6 = &DAT_006dace0;
    FUN_004039a0(f.slot6,0x78,f.line,0);
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc14,&DAT_006dace0,0xff);
    f.slot7 = &DAT_006dace0;
    FUN_004039a0(f.slot7,0x78,f.line,0);
  }
  else if (*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) == 0x14) {
    LoadStringA(DAT_006f7348,0x2292,&DAT_006dace0,0xff);
    f.slot8 = &DAT_006dace0;
    FUN_004039a0(f.slot8,0x78,100,0);
    f.line = f.line + 0xf;
    LoadStringA(DAT_006f7348,0x2293,&DAT_006dace0,0xff);
    f.slot9 = &DAT_006dace0;
    FUN_004039a0(f.slot9,0x78,f.line,0);
    f.line = f.line + 0xf;
    LoadStringA(DAT_006f7348,0x2294,&DAT_006dace0,0xff);
    f.slot10 = &DAT_006dace0;
    FUN_004039a0(f.slot10,0x78,f.line,0);
    f.line = f.line + 0x19;
    LoadStringA(DAT_006f7348,0x6b,&DAT_006dace0,0xff);
    f.slot11 = &DAT_006dace0;
    FUN_004039a0(f.slot11,0x78,f.line,0);
    f.base = f.line;
    f.line = f.line + 0xf;
    LoadStringA(DAT_006f7348,0x6c,&DAT_006dace0,0xff);
    f.slot12 = &DAT_006dace0;
    FUN_004039a0(f.slot12,0x78,f.line,0);
    f.line = f.line + 0xf;
    LoadStringA(DAT_006f7348,0x133,&DAT_006dace0,0xff);
    f.slot13 = &DAT_006dace0;
    FUN_004039a0(f.slot13,0x78,f.line,0);
    for (f.row = 3; f.row < 6; f.row = f.row + 1) {
      LoadStringA(DAT_006f7348,0x2237,&DAT_006dace0,0xff);
      f.slot14 = &DAT_006dace0;
      FUN_004039a0(f.slot14,0xdc,(f.row - 3) * 15 + f.base,0);
      if (((&DAT_0069ec14)[DAT_006dc7e0 * 0xe78 + f.row * 4] & 2) == 2) {
        LoadStringA(DAT_006f7348,0x2238,&DAT_006dace0,0xff);
        f.slot15 = &DAT_006dace0;
        FUN_004039a0(f.slot15,300,(f.row - 3) * 15 + f.base,0);
      }
      if (((&DAT_0069ec14)[DAT_006dc7e0 * 0xe78 + f.row * 4] & 4) == 4) {
        LoadStringA(DAT_006f7348,0x2239,&DAT_006dace0,0xff);
        f.slot16 = &DAT_006dace0;
        FUN_004039a0(f.slot16,0x15e,(f.row - 3) * 15 + f.base,0);
      }
    }
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc14,&DAT_006dace0,0xff);
    f.slot17 = &DAT_006dace0;
    FUN_004039a0(f.slot17,0x78,f.line,0);
  }
  else {
    LoadStringA(DAT_006f7348,0xc08,&DAT_006dace0,0xff);
    f.slot18 = &DAT_006dace0;
    FUN_004039a0(f.slot18,0x78,100,0);
    LoadStringA(DAT_006f7348,0xc11,&DAT_006dace0,0xff);
    f.slot19 = &DAT_006dace0;
    sprintf(f.text,f.slot19,FUN_004a6370(*(undefined4 *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
    f.line = f.line + 0x10;
    FUN_004039a0(f.text,f.x,f.line,0);
    LoadStringA(DAT_006f7348,0xc12,&DAT_006dace0,0xff);
    f.slot20 = &DAT_006dace0;
    sprintf(f.text,f.slot20,FUN_004087b0(*(undefined4 *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
    f.line = f.line + 0x10;
    FUN_004039a0(f.text,f.x,f.line,0);
    f.line = f.line + 0x10;
    LoadStringA(DAT_006f7348,0xc14,&DAT_006dace0,0xff);
    f.slot21 = &DAT_006dace0;
    FUN_004039a0(f.slot21,0x78,f.line,0);
  }
  f.line = f.line + -0x10;
  LoadStringA(DAT_006f7348,0xa18,&DAT_006dace0,0xff);
  f.slot22 = &DAT_006dace0;
  FUN_00427c40(f.slot22,0x122,f.line + 0x20,0xb);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0xa18,&DAT_006dace0,0xff);
  f.slot23 = &DAT_006dace0;
  FUN_004039a0(f.slot23,0x122,f.line + 0x32,0);
}
