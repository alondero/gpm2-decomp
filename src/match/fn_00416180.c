// MATCH: exact
// Oracle function at virtual address 0x00416180. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0();
undefined * FUN_004087b0(int param_1);
undefined4 FUN_0042af30(uint param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00416180(void)

{
  struct frame {
    char *string5;
    char *string4;
    char *string3;
    char *string2;
    char *string1;
    int inner;
    uint team;
    int outer;
    int index;
    int coords [3];
  } f;

  f.outer = 0;
  f.team = 0;
  f.coords[0] = 0xb4;
  f.coords[1] = 0x140;
  f.coords[2] = 0x1cc;
  FUN_0044ad40(4,DAT_00715088 + -1,1);
  LoadStringA(DAT_006f7348,0x2203,&DAT_006dace0,0xff);
  f.string1 = &DAT_006dace0;
  FUN_00406de0(f.string1,0x14,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x134,&DAT_006dace0,0xff);
  f.string2 = &DAT_006dace0;
  FUN_00406de0(f.string2,0xb4,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x135,&DAT_006dace0,0xff);
  f.string3 = &DAT_006dace0;
  FUN_00406de0(f.string3,0x140,0x24,0,0xdc);
  LoadStringA(DAT_006f7348,0x136,&DAT_006dace0,0xff);
  f.string4 = &DAT_006dace0;
  FUN_00406de0(f.string4,0x1cc,0x24,0,0xdc);
  goto outer_test;
outer_increment:
  f.outer++;
outer_test:
  _asm mov eax, dword ptr DAT_00715088
  _asm sub eax, 4
  _asm cmp eax, f.outer
  _asm jle outer_done
    f.team = *(uint *)(&DAT_006e574c + (f.outer + 4) * 0x40);
    if (DAT_006b7588 == f.team) {
      DAT_006dd4f8 = 'd';
    }
    else {
      DAT_006dd4f8 = -0x24;
    }
    FUN_00406de0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[f.team * 0xe78] * 0x14,0x14,
                 (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744,0,(int)DAT_006dd4f8);
    for (f.inner = 0; f.inner < 3; f.inner++) {
      if ((DAT_006b7575 == f.inner) && (DAT_006b7588 == f.team)) {
        DAT_006dd4f8 = -0x24;
      }
      else {
        DAT_006dd4f8 = '';
      }
      f.index = FUN_004417d0(f.team,f.inner) - 1;
      if (0 <= f.index) {
        if (FUN_0042af30(f.index) != 0) {
          DAT_006dd4f8 = -0x20;
        }
      }
      if (0 <= f.index) {
        FUN_00406de0(FUN_004087b0(f.index),f.coords[f.inner],
                     (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744,0,
                     (int)DAT_006dd4f8);
      }
      else {
        LoadStringA(DAT_006f7348,0x125c,&DAT_006dace0,0xff);
        f.string5 = &DAT_006dace0;
        FUN_00406de0(f.string5,f.coords[f.inner],
                     (&DAT_006e5728)[(f.outer + 4) * 0x10] - DAT_006be744,0,(int)DAT_006dd4f8);
      }
    }
  _asm jmp outer_increment
outer_done:
  ;
}
