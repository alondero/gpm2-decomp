// MATCH: exact
// Oracle function at virtual address 0x0040a980. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_006b9554;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00713d50;
extern unsigned char DAT_00713d54;
extern unsigned char DAT_00713d58;
extern unsigned char DAT_00713d5c;
extern unsigned int DAT_00715408;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00404210(undefined1 param_1);
int FUN_00404f90(int param_1,int param_2,int param_3,int param_4);
int FUN_00405150(int param_1,undefined4 param_2,int param_3);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_0040ada0(int param_1,int param_2,int param_3,int param_4);
int FUN_0040ae50(int param_1);

void FUN_0040a980(int param_1,int param_2,int param_3,undefined4 param_4,char *param_5)

{
  struct frame {
    char current;
    int xbase;
    int xcursor;
    char text[52];
    int box;
    char *cursor;
    int ybase;
    int width;
    int length;
  } f;
  
  f.cursor = param_5;
  f.xbase = param_1 + 10;
  f.ybase = param_2 + 8;
  f.length = 0;
  FUN_0040ada0(param_1,param_2,param_3 * 0x10 + param_1 + 0x14,param_2 + 200);
  DAT_006dd4f8 = 10;
  DAT_006b9554 = 0;
  for (f.box = 0; f.box < 0xf; f.box = f.box + 1) {
    *(undefined4 *)(&DAT_00713d50 + f.box * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d54 + f.box * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d58 + f.box * 0x14) = 0;
    *(undefined4 *)(&DAT_00713d5c + f.box * 0x14) = 0;
  }
  FUN_00404f90(param_1,param_2,param_3,param_4);
  param_2 = f.ybase;
  f.box = 0;
outer_test:
  if (*f.cursor == '@') goto outer_done;
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax]
  _asm cmp eax, 0x7e
  _asm jne not_tilde
  param_2 = param_2 - 1;
  FUN_00405150(param_1,param_2,param_3);
  param_2 = param_2 + 0xb;
  f.cursor = f.cursor + 2;
  goto outer_join;
not_tilde:
  _asm mov eax, dword ptr [ebp - 0x10]
  _asm movsx eax, byte ptr [eax]
  _asm test eax, eax
  _asm je empty_string
  *(int *)(&DAT_00713d50 + f.box * 0x14) = f.xbase - 10;
  *(int *)(&DAT_00713d54 + f.box * 0x14) = param_2;
  *(int *)(&DAT_00713d58 + f.box * 0x14) = (f.xbase - 10) + param_3 * 0x10;
  *(int *)(&DAT_00713d5c + f.box * 0x14) = param_2 + 0xf;
  f.box = f.box + 1;
  f.length = 0;
  f.xcursor = f.xbase;
  f.current = *f.cursor;
  f.cursor = f.cursor + 1;
string_test:
  _asm movsx eax, byte ptr [ebp - 0x54]
  _asm test eax, eax
  _asm je string_done
  _asm movsx eax, byte ptr [ebp - 0x54]
  _asm cmp eax, 0x26
  _asm jne normal_character
  f.width = FUN_00404210((uint)(byte)*f.cursor);
  FUN_00405530(f.xcursor,param_2 + 0xc,f.width + f.xcursor,param_2 + 0xc,10);
  goto string_next;
normal_character:
  f.text[f.length] = f.current;
  f.length = f.length + 1;
  f.xcursor = f.xcursor + FUN_00404210((int)f.current) + 1;
string_next:
  f.current = *f.cursor;
  f.cursor = f.cursor + 1;
  goto string_test;
string_done:
  f.text[f.length] = '\0';
  FUN_004039a0(f.text,f.xbase,param_2,7);
  param_2 = param_2 + 0x10;
  goto outer_join;
empty_string:
  f.cursor = f.cursor + 1;
outer_join:
  goto outer_test;
outer_done:
  DAT_006b9554 = f.box - 1;
  FUN_0040ae50(DAT_00715408);
}
