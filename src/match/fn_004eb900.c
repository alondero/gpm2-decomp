// MATCH: exact
// Oracle function at virtual address 0x004eb900. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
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

extern short DAT_0066dc40;
extern short DAT_0066dc4e;
extern short DAT_0066dc5c;
extern char DAT_0069eb3b;
extern char DAT_006adb21;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
int FUN_00403d00();
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00414540(undefined4 param_1);
char * FUN_00520450(char *param_1);
int strchr();
int strcpy();

void FUN_004eb900(void)

{
  struct frame {
    int cache2392;
    int cache2391;
    int cache22fa;
    int y;
    char *split;
    char text[100];
    int xright;
    int xmiddle;
    int xleft;
  } f;
  
  f.xleft = 0x91;
  f.xmiddle = 0x12f;
  f.xright = 0x1cb;
  FUN_0040bd30(0x48);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x22fa,&DAT_006dace0,0xff);
  f.cache22fa = (int)&DAT_006dace0;
  FUN_00403d00(f.cache22fa,f.xmiddle,0x11e,4);
  if ((uint)(byte)(&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[DAT_0066dc40 * 0xae] * 0xe78] == 1) {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  strcpy(f.text,(char *)FUN_004087b0((int)DAT_0066dc40));
  f.split = strchr(f.text,0x20);
  *f.split = '\0';
  f.split = f.split + 1;
  FUN_00403d00(f.text,f.xmiddle,0x130,4);
  FUN_00403d00(f.split,f.xmiddle,0x140,4);
  FUN_00414540((int)DAT_0066dc40);
  FUN_004091c0(0,0x10f,0x16b,0x40,0x40,DAT_00713cf0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2391,&DAT_006dace0,0xff);
  f.cache2391 = (int)&DAT_006dace0;
  FUN_00403d00(f.cache2391,f.xleft,0x144,4);
  LoadStringA(DAT_006f7348,0x2392,&DAT_006dace0,0xff);
  f.cache2392 = (int)&DAT_006dace0;
  FUN_00403d00(f.cache2392,f.xright,0x155,4);
  if ((uint)(byte)(&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[DAT_0066dc4e * 0xae] * 0xe78] == 1) {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  strcpy(f.text,(char *)FUN_004087b0((int)DAT_0066dc4e));
  f.y = 0x156;
  f.split = strchr(f.text,0x20);
  if (f.split != (char *)0x0) {
    *f.split = '\0';
    FUN_00403d00(f.text,f.xleft,f.y,4);
    *f.split = ' ';
    f.y = f.y + 0x10;
  }
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 4]
  _asm push eax
  _asm lea eax, [ebp - 0x70]
  _asm push eax
  _asm call FUN_00520450
  _asm add esp, 4
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  FUN_00414540((int)DAT_0066dc4e);
  FUN_004091c0(0,0x71,0x188,0x40,0x40,DAT_00713cf0);
  if ((uint)(byte)(&DAT_0069eb3b)[(uint)(byte)(&DAT_006adb21)[DAT_0066dc5c * 0xae] * 0xe78] == 1) {
    DAT_006dd4f8 = 0xe0;
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  strcpy(f.text,(char *)FUN_004087b0((int)DAT_0066dc5c));
  f.y = 0x165;
  f.split = strchr(f.text,0x20);
  if (f.split != (char *)0x0) {
    *f.split = '\0';
    FUN_00403d00(f.text,f.xright,f.y,4);
    *f.split = ' ';
    f.y = f.y + 0x10;
  }
  _asm push 4
  _asm mov eax, dword ptr [ebp - 0x78]
  _asm push eax
  _asm mov eax, dword ptr [ebp - 0xc]
  _asm push eax
  _asm lea eax, [ebp - 0x70]
  _asm push eax
  _asm call FUN_00520450
  _asm add esp, 4
  _asm push eax
  _asm call FUN_00403d00
  _asm add esp, 0x10
  FUN_00414540((int)DAT_0066dc5c);
  FUN_004091c0(0,0x1ab,0x188,0x40,0x40,DAT_00713cf0);
}
