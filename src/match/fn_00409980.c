// MATCH: exact
// Oracle function at virtual address 0x00409980. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT24(x) ((int)(x))
#define SEXT12(x) ((short)(char)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern unsigned char DAT_006ba800;
extern unsigned char DAT_006bd6e0;
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);

void FUN_00409980(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
                 int param_6,int param_7)

{
  struct frame {
    int *palette;
    int local_44 [13];
    int outer;
    int inner;
    byte *local_c;
    byte *local_8;
  } f;

  f.local_8 = (byte *)param_6;
  f.local_c = &DAT_006ba800;
  f.local_44[0] = 0;
  f.local_44[1] = 0;
  f.local_44[2] = 0x100;
  f.local_44[3] = 0x400;
  f.local_44[4] = 0x500;
  f.local_44[5] = 0x600;
  f.local_44[6] = 0x700;
  f.local_44[7] = 0x800;
  f.local_44[8] = 0x900;
  f.local_44[9] = 0xc00;
  f.local_44[10] = 0xd00;
  f.local_44[0xb] = 0xe00;
  f.local_44[0xc] = 0xf00;
  f.palette = f.local_44;
  _asm mov eax, dword ptr [ebp + 8]
  _asm imul eax, dword ptr [ebp + 0x18]
  _asm imul eax, dword ptr [ebp + 0x14]
  _asm add dword ptr [ebp - 4], eax
  for (f.outer = 0; f.outer < param_5; f.outer = f.outer + 1) {
    for (f.inner = 0; f.inner < param_4; f.inner = f.inner + 1) {
      if ((*f.local_8 <= 6) && (*f.local_8 != 0)) {
        *f.local_c = (&DAT_006bd6e0)[param_7 + f.palette[*f.local_8]];
      }
      else {
        *f.local_c = *f.local_8;
      }
      f.local_8 = f.local_8 + 1;
      f.local_c = f.local_c + 1;
    }
  }
  FUN_004091c0(0,param_2,param_3,param_4,param_5,&DAT_006ba800);
}
