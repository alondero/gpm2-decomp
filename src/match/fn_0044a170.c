// MATCH: exact
// Oracle function at virtual address 0x0044a170. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0069743c;
extern int DAT_00697440;
extern unsigned int DAT_00697444;
extern unsigned int DAT_0069c8bc;
extern unsigned char DAT_0069c8cd;
extern unsigned int DAT_0069c8f8;
extern unsigned char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c948;
extern unsigned char DAT_0069c990;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned char DAT_00716fc0;
extern unsigned char DAT_00716fd0;
extern unsigned char DAT_00717440;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_004066b0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5,undefined4 param_6);
int FUN_00406770(byte param_1);
int FUN_00407420(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_0044a4c0(void);
int FUN_0044a6e0(void);
int FUN_0044ac50(int param_1,byte param_2);

void FUN_0044a170(int param_1,byte param_2,undefined4 param_3)

{
  struct {
    char *string;
    int row;
    int format_base;
    int y;
    int x;
    int row_height;
    int text_width;
    int width_copy;
    int right;
  } f;

  f.row = 0;
  f.x = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  f.y = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  f.right = *(int *)(&DAT_00692f7c + param_1 * 0x40);
  DAT_00697444 = param_1;
  FUN_0044ac50(DAT_00697444,0x42);
  DAT_00697440 = 0x50;
  for (; f.row < (int)(uint)(byte)(&DAT_00716fc0)[param_2]; f.row = f.row + 1) {
    LoadStringA(DAT_006f7348,*(int *)(&DAT_00716fd0 + (uint)param_2 * 4) + f.row,&DAT_006dace0,
                0xff);
    f.string = &DAT_006dace0;
    f.text_width = FUN_00407d40(f.string,0) + 0x20;
    _asm mov eax, dword ptr [ebp - 0xc]
    _asm cmp dword ptr DAT_00697440, eax
    _asm jge width_done
    DAT_00697440 = f.text_width;
width_done:
    ;
  }
  DAT_0069743c = 0;
  for (f.row = 0; f.row < (int)(uint)param_2; f.row = f.row + 1) {
    DAT_0069743c = DAT_0069743c + (uint)(byte)(&DAT_00716fc0)[f.row] * 2;
  }
  _asm mov eax, dword ptr DAT_00697440
  _asm add eax, dword ptr [ebp - 0x14]
  _asm cmp eax, 0x27e
  _asm jle x_done
  f.x = f.right - DAT_00697440;
x_done:
  ;
  if (f.x < 0) {
    f.x = 0;
  }
  f.row_height = (uint)(byte)(&DAT_00716fc0)[param_2] * 0x10;
  if (0x1cb < *(int *)(&DAT_00692f80 + param_1 * 0x40) + f.row_height) {
    f.y = *(int *)(&DAT_00692f78 + param_1 * 0x40) - f.row_height;
  }
  else {
    f.y = *(int *)(&DAT_00692f80 + param_1 * 0x40);
  }
  if (f.y < 0x15) {
    f.y = 0x15;
  }
  f.width_copy = DAT_00697440;
  DAT_0069c8cd = 0;
  DAT_0069c8f8 = 0;
  DAT_0069c990 = param_2;
  DAT_0069c93e = 0xff;
  f.format_base = *(int *)(&DAT_00716fd0 + (uint)param_2 * 4);
  DAT_0069c948 = 0;
  DAT_0069c8bc = param_3;
  FUN_00405b30(&DAT_00717440,0,0,1,(void *)FUN_0044a4c0,(void *)FUN_0044a6e0);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_0071508c = DAT_0071508c | 4;
  DAT_006e8eec = 0;
  DAT_006be744 = 0;
  DAT_0069c944 = (undefined2)f.x;
  DAT_0069c946 = (undefined2)f.y;
  for (f.row = 0; f.row < (int)(uint)(byte)(&DAT_00716fc0)[param_2]; f.row = f.row + 1)
  {
    FUN_00407420(f.row,DAT_0069c944,f.y,DAT_00697440,0x10);
    f.y = f.y + 0x10;
  }
  FUN_00407420(0xffffffff,0,0,0x280,0x1cc);
  FUN_004066b0(0x15,0,0,1,1,0x4026);
  FUN_004066b0(0x16,0,0,1,1,0x4028);
  FUN_004066b0(0x17,0,0,1,1,0x400d);
  FUN_004066b0(0x17,0,0,1,1,0x4020);
  FUN_004066b0(0x18,0,0,1,1,0x401b);
  FUN_00406770(0);
  DAT_00715090 = (uint)(byte)(&DAT_00716fc0)[param_2];
}
