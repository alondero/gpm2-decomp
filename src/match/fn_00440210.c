// MATCH: exact
// Oracle function at virtual address 0x00440210. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069defd;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b60d0;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_0071714c;
extern unsigned char DAT_00717150;
extern unsigned char DAT_00717154;
extern unsigned char DAT_00717158;
extern char s_custom_pcx_00717140[];
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00440620(void);
int FUN_00440b00(void);
int FUN_00449fb0(byte param_1);
int FUN_0046f4f0(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
char * FUN_00477ad0(char *param_1,char *param_2);

void FUN_00440210(int param_1)

{
  struct frame {
    int title;
    int row;
    int step;
    char text[32];
    int x;
    int height;
    int count;
    int selected;
    char *first;
    char *second;
  } f;
  
  f.step = 0x14;
  DAT_0069c998 = param_1;
  FUN_00411d80(s_custom_pcx_00717140,0x14);
  if (DAT_0069c998 != 5) {
    f.x = 0x19e;
    f.selected = 0;
    f.count = 0xd;
  }
  else {
    f.x = 0;
    f.selected = 1;
    f.count = 0x10;
  }
  LoadStringA(DAT_006f7348,DAT_0069c998 + 0x11e3,&DAT_006dace0,0xff);
  f.title = (int)&DAT_006dace0;
  FUN_00405b30(f.title,0x260,f.x,f.selected,(void *)FUN_00440620,(void *)FUN_00440b00);
  if (DAT_0069c998 != 5) {
    DAT_006f734c = DAT_006f734c - 0xa4;
  }
  else {
    DAT_006f734c = DAT_006f734c - 0x40;
  }
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  if (DAT_0069c998 != 5) {
    FUN_004066f0(0,DAT_006e8eec + 0xc5,0x50,DAT_006e8eec + 300,f.count * f.step + 0x4a);
  }
  for (f.row = 0;; f.row = f.row + 1) {
    _asm mov eax, dword ptr [ebp - 0x40]
    _asm cmp dword ptr [ebp - 0x10], eax
    _asm jle LOOP0_DONE
    f.height = 0xf;
    switch(DAT_0069c998) {
    case 1:
      f.first = &DAT_006b10e0 + (char)(&DAT_006b3d30)[f.row * 0x4c] * 0x14;
      break;
    case 2:
      f.first = &DAT_006aceb0 + (char)(&DAT_006ac4e0)[f.row * 0x4c] * 0x14;
      break;
    case 3:
      f.first = &DAT_0069dc50 + (char)(&DAT_006ad150)[f.row * 0x4c] * 0x14;
      break;
    case 4:
      f.first = &DAT_006b30e0 + (char)(&DAT_0069d240)[f.row * 0x4e] * 0x14;
      break;
    case 5:
      f.first = &DAT_0069e890 + (char)(&DAT_0069def0)[f.row * 0x20] * 0x14;
      f.second = &DAT_006b60d0 + (char)(&DAT_0069defd)[f.row * 0x20] * 0x14;
      f.height = 0xc;
    default:
      break;
    }
    FUN_00477ad0(f.first,f.text);
    FUN_0046f4f0(0x14,(f.step | 0) * f.row + 0x2c,0xa5,(f.step | 0) * f.row + 0x3e,0,f.height,f.text,8);
    if (DAT_0069c998 == 5) {
      FUN_00477ad0(f.second,f.text);
      FUN_0046f4f0(200,(f.step | 0) * f.row + 0x2c,0x17c,(f.step | 0) * f.row + 0x3e,0,f.height,f.text,8);
    }
  }
LOOP0_DONE:
  if (DAT_0069c998 == 5) {
    for (f.row = 0;; f.row = f.row + 1) {
      _asm mov eax, dword ptr [ebp - 0x40]
      _asm cmp dword ptr [ebp - 0x10], eax
      _asm jle LOOP1_DONE
      FUN_00405f00(1,&DAT_0071714c,0x19a,(f.step | 0) * f.row + 0x2b,2,0x2d,0xe,0,0x10);
      FUN_00405f00(2,&DAT_00717150,0x1fe,(f.step | 0) * f.row + 0x2b,2,0x3d,0xe,0,8);
    }
LOOP1_DONE:
    ;
  }
  else {
    for (f.row = 0;; f.row = f.row + 1) {
      _asm mov eax, dword ptr [ebp - 0x40]
      _asm cmp dword ptr [ebp - 0x10], eax
      _asm jle LOOP2_DONE
      FUN_00405f00(1,&DAT_00717154,0x136,(f.step | 0) * f.row + 0x2b,2,0x2d,0xe,0,0x10);
      FUN_00405f00(2,&DAT_00717158,0x19a,(f.step | 0) * f.row + 0x2b,2,0x3d,0xe,0,8);
    }
  }
LOOP2_DONE:
  FUN_00406770(0);
}
