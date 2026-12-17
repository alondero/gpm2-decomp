// MATCH: exact
// Oracle function at virtual address 0x004cc8c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb8e;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined * FUN_004087b0(int param_1);
int FUN_00427580(int param_1,int param_2);
undefined * FUN_0042aef0(int param_1,int param_2);
undefined4 FUN_0042af30(uint param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int rand();
int sprintf();

void FUN_004cc8c0(int param_1,int param_2)

{
  struct {
    int caption_string;
    int format_string;
    int name_string;
    int row;
    int count;
    int values[6];
    undefined *record;
    int compound;
    int session;
    int durability;
    int *out;
    char text[200];
    int slot;
  } f;

  for (f.row = param_1; f.row <= param_2; f.row = f.row + 1) {
    f.count = 0;
    f.out = f.values;
    if ((&DAT_0069eb3b)[f.row * 0xe78] != '\x02') {
      for (f.session = 0; f.session < 3; f.session = f.session + 1) {
        if ((FUN_004417d0(f.row,f.session) == 0) &&
           (((&DAT_0069eb3b)[f.row * 0xe78] == '\0' || (f.session < 2)))) {
          f.slot = 0;
          while ((((&DAT_006adb8e)[f.slot * 0xae] != '\0' ||
                  ((&DAT_006adb21)[f.slot * 0xae] != '\x0e')) && (f.slot < 0x4e))) {
            f.slot = f.slot + 1;
          }
          if (f.slot >= 0x4e) {
            f.slot = (int)(char)FUN_00427580(0xffffffff,f.slot);
          }
          else {
            f.record = &DAT_006adb20 + f.slot * 0xae;
          }
          _asm call rand
          _asm add eax, eax
          _asm mov ecx, 0x7fff
          _asm cdq
          _asm idiv ecx
          _asm shl eax, 4
          _asm xor ecx, ecx
          _asm mov cl, byte ptr DAT_0069cf0c
          _asm movsx edx, word ptr DAT_0069eb24
          _asm sub eax, edx
          _asm add eax, ecx
          _asm mov dword ptr [ebp - 0xd4], eax
          if ((&DAT_0069eb3b)[f.row * 0xe78] == '\x01') {
            f.durability = 1;
          }
          else {
            if (FUN_0042af30(f.slot) != 0) {
              f.compound = (int)FUN_0042aef0(f.row,f.session);
              if (*(short *)(f.compound + 0x32) > 0) {
                f.durability = (int)*(short *)(f.compound + 0x32);
              }
              else {
                f.durability = 1;
              }
            }
          }
          f.record[1] = (undefined1)f.row;
          f.record[2] = (undefined1)f.session;
          f.record[9] = (undefined1)f.durability;
          f.record[8] = f.record[9];
          if ((&DAT_0069eb3b)[f.row * 0xe78] == '\x01') {
            LoadStringA(DAT_006f7348,f.session + 0x134,&DAT_006e8a00,0xff);
            f.name_string = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348,0x23a0,&DAT_006dace0,0xff);
            f.format_string = (int)&DAT_006dace0;
            sprintf(f.text,f.format_string,f.name_string,FUN_004087b0(f.slot));
            _asm cmp dword ptr DAT_0057b2ee, 0
            _asm je message_body
            _asm jmp message_done
message_body:
            LoadStringA(DAT_006f7348,0x2201,&DAT_006dace0,0xff);
            f.caption_string = (int)&DAT_006dace0;
            FUN_0044d8a0(DAT_006e932c,f.text,f.caption_string,0);
message_done:
            ;
            *f.out = f.session;
            f.out = f.out + 1;
            *f.out = f.slot;
            f.out = f.out + 1;
            f.count = f.count + 1;
          }
        }
      }
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        _asm cmp dword ptr [ebp - 0x100], 0
        _asm jl outer_bottom
        _asm mov eax, dword ptr [ebp - 0x100]
        _asm cmp dword ptr DAT_0057b2ea, eax
        _asm jle outer_bottom
        FUN_00506c40(0x55,0,f.row,0,&f.count,0x1c);
      }
outer_bottom:
      ;
    }
  }
}
