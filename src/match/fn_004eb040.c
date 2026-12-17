// MATCH: exact
// Oracle function at virtual address 0x004eb040. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned char DAT_00645dda;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0069cebc;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
extern unsigned int DAT_0071be7c;
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040d810(undefined4 param_1,int param_2,undefined4 param_3,undefined1 param_4, undefined4 param_5,byte param_6);
int FUN_00411bf0(byte *param_1);
int FUN_00412760(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fce0(void);
char * FUN_00520450(char *param_1);
int strcpy();

void FUN_004eb040(void)

{
  struct frame {
    int footer2;
    int footer1;
    int index;
    char *name;
    int width;
    int record;
    int counter;
    int y;
    char text[52];
    int participant;
  } f;
  
  f.y = DAT_005b0b04;
  f.index = (int)(unsigned char)DAT_005b0ae0;
  _asm inc dword ptr DAT_0071be7c
  _asm cmp dword ptr DAT_0071be7c, 3
  _asm jge LAB_004eb078
  _asm jmp LAB_004eb3e4
  _asm jmp LAB_004eb082
LAB_004eb078:
  _asm mov dword ptr DAT_0071be7c, 0
LAB_004eb082:
  FUN_00412760();
  if (0x1a < DAT_00645dda) {
    DAT_00645dda = 0x1a;
  }
  _asm movsx eax, word ptr DAT_0069cebc
  _asm xor ecx, ecx
  _asm mov cl, byte ptr DAT_00645dda
  _asm cmp eax, ecx
  _asm jl LAB_004eb0b7
  _asm mov eax, ecx
LAB_004eb0b7:
  _asm mov byte ptr DAT_00645dda, al
  if ((int)(unsigned char)DAT_00645dda == f.index) {
    DAT_005b0ae0 = 0;
    f.index = (int)(unsigned char)DAT_005b0ae0;
  }
  f.y = 0x46;
  for (f.counter = 0; f.counter < 8; f.counter = f.counter + 1) {
    if ((int)(unsigned char)DAT_00645dda > f.index) {
      f.participant = (int)(&DAT_0066dc40)[f.index * 7];
      f.record = (int)(&DAT_0066dc42)[f.index * 7];
      _asm mov eax, dword ptr [ebp - 0x50]
      _asm mov ecx, eax
      _asm shl eax, 3
      _asm sub eax, ecx
      _asm movsx eax, word ptr DAT_0066dc42[eax*2]
      _asm cmp eax, -1
      _asm je SENTINEL_ZERO
      f.participant = (int)(&DAT_0066dc40)[f.index * 7];
      f.record = (int)(&DAT_0066dc42)[f.index * 7];
      f.name = FUN_00520450(FUN_004087b0(f.participant));
      FUN_004091c0(f.index,0x32,f.y - 3,0x21,0x21,DAT_00713cf0);
      FUN_004091c0((&DAT_0069eb33)[f.record * 0xe78],0x136,f.y,0x80,0x1e,DAT_006f7344);
      f.y = f.y + 3;
      if ((&DAT_0069eb3b)[f.record * 0xe78] == '') {
        FUN_0040d810(f.name,0x82,f.y,0xe0,0,0);
      }
      else {
        FUN_0040d810(f.name,0x82,f.y,0xdc,0,0);
      }
      FUN_0040d810(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[f.record * 0xe78] * 0x14,0x1cc,f.y,
                   0xe0,0,0);
      f.y = f.y + 0x20;
      f.index = f.index + 1;
      DAT_005b0ae0++;
      goto ROW_INNER_DONE;
SENTINEL_ZERO:
      DAT_005b0ae0 = 0;
ROW_INNER_DONE:
      ;
    }
    else {
      DAT_005b0ae0 = 0;
    }
  }
  if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
    FUN_0044eb90(1,0x40);
  }
  else {
    FUN_0044eb90(1,0);
  }
  strcpy(f.text,&DAT_005b0af0);
  FUN_00411bf0(f.text);
  LoadStringA(DAT_006f7348,0x7d2,&DAT_006dace0,0xff);
  f.footer1 = (int)&DAT_006dace0;
  f.width = FUN_0040d810(f.footer1,0x15,0x1b,10,0,0);
  FUN_0040d810(f.text,f.width,0x1b,10,0,0);
  LoadStringA(DAT_006f7348,0x7d2,&DAT_006dace0,0xff);
  f.footer2 = (int)&DAT_006dace0;
  f.width = FUN_0040d810(f.footer2,0x13,0x19,0xdc,0,0);
  FUN_0040d810(f.text,f.width,0x19,0xe0,0,0);
  FUN_0044d6a0(0,0,0x280,0x1e0);
LAB_004eb3e4:
  ;
}
