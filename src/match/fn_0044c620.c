// MATCH: exact
// Oracle function at virtual address 0x0044c620. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f04;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00506b90(undefined4 param_1,uint param_2,undefined4 *param_3,int param_4);
int FUN_00507e90(void);
int strcpy();

void FUN_0044c620(int param_1)

{
  struct {
    int outer_mode;
    int inner_mode;
    int format;
    int entity;
    int row;
    int *entry;
    int packet[6];
    int available;
    int mode;
  } f;

  f.row = 0;
  f.available = 1;
  f.mode = *(int *)(param_1 + 0x10);
  f.entry = (int *)(param_1 + 0x20);
  for (; f.row < 4; f.row = f.row + 1) {
    if (f.entry[5] != 0) {
      f.inner_mode = f.mode;
      _asm jmp inner_mode_test
inner_mode_body:
      if (*f.entry != 0) {
        f.available = 0;
      }
      goto inner_mode_done;
      _asm jmp inner_mode_done
inner_mode_test:
      _asm cmp dword ptr [ebp - 0x34], 2
      _asm je inner_mode_body
      _asm jmp inner_mode_done
inner_mode_done:
      ;
    }
    f.entry = f.entry + 6;
  }
  f.outer_mode = f.mode;
  _asm jmp outer_mode_test
outer_mode_body:
  {
    if (f.available == 0) {
      FUN_00507e90();
      LoadStringA(DAT_006f7348,0x3a9f,&DAT_006e8a00,0xff);
      f.entity = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x3aa0,&DAT_006dace0,0xff);
      f.format = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.format,f.entity,0);
    }
    else {
      f.packet[4] = 3;
      f.packet[0] = DAT_0069c994;
      f.packet[1] = DAT_0057b2e6;
      strcpy(&DAT_00589f00 + DAT_0057b2e6 * 0x22 + 4,
             &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14);
      FUN_00506b90(0xfc,0,f.packet,0);
    }
  }
  _asm jmp function_done
  _asm jmp function_done
outer_mode_test:
  _asm cmp dword ptr [ebp - 0x38], 2
  _asm je outer_mode_body
  _asm jmp function_done
function_done:
  ;
}
