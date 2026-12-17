// MATCH: exact
// Oracle function at virtual address 0x0050b460. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern char DAT_0066d3b6;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006ac440;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7350;
extern unsigned char DAT_00715080;
extern unsigned char DAT_0071becc;
extern char s_pit_boy_pcx_0071bec0[];
int FUN_00407550(void);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004a2100(code *param_1);
int FUN_0050b630(char *param_1,int param_2,undefined4 param_3);
int strcpy();

void FUN_0050b460(void)

{
  struct {
    int format;
    int step;
    int first_y;
    int x;
    int y;
    int string_id;
    char text[32];
    int coords[6];
  } f;

  f.coords[0] = 0;
  f.coords[1] = 0x1b4;
  f.coords[2] = 0x170;
  f.coords[3] = 0x130;
  f.coords[4] = 0xf0;
  f.coords[5] = 0xb0;
  f.x = 0x80;
  f.first_y = 0x15b;
  f.y = 0x15a;
  f.step = 0;
  if (FUN_004112e0() != 0) {
    FUN_004a2100((void *)FUN_00407550);
  }
  FUN_00411d80(s_pit_boy_pcx_0071bec0,4);
  if (DAT_0066dc37 == 5) {
    for (f.step = 0; f.step < 5; f.step = f.step + 1) {
      FUN_004091c0(f.step + 5,f.coords[5 - f.step],0x7c,0x18,0x1c,DAT_006f7344 + 20000);
    }
  }
  FUN_004126e0();
  DAT_00715080 = 0xff;
  DAT_006dd4f8 = 0xb;
  FUN_0050b630(&DAT_006ac440,f.x,f.first_y);
  strcpy(f.text,&DAT_0071becc);
  f.string_id = (uint)DAT_0066dc37 * 3 + 0x912;
  for (f.step = 0; f.step < 2; f.step = f.step + 1) {
    f.y = f.y + 0x1a;
    LoadStringA(DAT_006f7348,f.string_id++,&DAT_006dace0,0xff);
    f.format = (int)&DAT_006dace0;
    FUN_0050b630(f.format,f.x,f.y);
  }
  FUN_00427b70(f.x,f.y + 0x16,0x14,0x14,0xb);
  FUN_004091c0(DAT_0066d3b6 + 0x4e,f.x,f.y + 0x16,0x14,0x14,DAT_006f7350);
}
