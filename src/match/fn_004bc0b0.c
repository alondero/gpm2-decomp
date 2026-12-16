// MATCH: exact
// Oracle function at virtual address 0x004bc0b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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
extern int DAT_0057b2ea;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb5f;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_0069f62a;
extern unsigned char DAT_0069f62c;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb33;
extern unsigned char DAT_006adb4c;
extern unsigned char DAT_006adb50;
int FUN_0042be60(void);
int FUN_00430cf0(void);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_004724d0(void);
int FUN_004bc6b0(void);
int FUN_004bedf0(void);
int FUN_004bf170(void);
int FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3);
int FUN_004cbb90(undefined1 param_1,byte param_2,undefined1 param_3);
int FUN_004d1630(void);
int rand();

void FUN_004bc0b0(void)

{
  struct frame {
    int iVar3;
    int local_1c;
    int cVar1;
    int local_14;
    int iVar2;
    int firstresult;
    int local_8;
  } f;
  
  for (f.local_1c = 0; f.local_1c < 0xd; f.local_1c = f.local_1c + 1) {
    if (((&DAT_0069eb3b)[f.local_1c * 0xe78] == '\x01') &&
       (((*(uint *)(&DAT_0069f4ec + f.local_1c * 0xe78) <= 0 || (DAT_006adb1e == '\n')) ||
        ((DAT_006adb1e == '\x02' && (DAT_0069f2a4 != '\0')))))) {
      (&DAT_0069eb3b)[f.local_1c * 0xe78] = 5;
    }
  }
  for (f.local_1c = 0; f.local_1c < 0x4e; f.local_1c = f.local_1c + 1) {
    if ((&DAT_006adb50)[f.local_1c * 0xae] == '\x01') {
      f.iVar2 = (rand() * 3) / 0x7fff;
      switch (f.iVar2) {
      case 1:
        if (500000 < *(int *)(&DAT_006adb4c + f.local_1c * 0xae)) {
          *(int *)(&DAT_006adb4c + f.local_1c * 0xae) =
               *(int *)(&DAT_006adb4c + f.local_1c * 0xae) + -500000;
        }
        break;
      case 2:
        if (*(int *)(&DAT_006adb4c + f.local_1c * 0xae) < 3500000) {
          *(int *)(&DAT_006adb4c + f.local_1c * 0xae) =
               *(int *)(&DAT_006adb4c + f.local_1c * 0xae) + 500000;
        }
        break;
      }
    }
  }
  for (f.local_1c = 0; f.local_1c < 0x4e; f.local_1c = f.local_1c + 1) {
    if ((&DAT_006adb50)[f.local_1c * 0xae] == '\x01') {
      f.iVar2 = (rand() * 3) / 0x7fff;
      switch (f.iVar2) {
      case 1:
        if (500000 < *(int *)(&DAT_006adb4c + f.local_1c * 0xae)) {
          *(int *)(&DAT_006adb4c + f.local_1c * 0xae) =
               *(int *)(&DAT_006adb4c + f.local_1c * 0xae) + -500000;
        }
        break;
      case 2:
        if (*(int *)(&DAT_006adb4c + f.local_1c * 0xae) < 3500000) {
          *(int *)(&DAT_006adb4c + f.local_1c * 0xae) =
               *(int *)(&DAT_006adb4c + f.local_1c * 0xae) + 5000000;
        }
        break;
      }
    }
  }
  FUN_004c3c40(0x26,0,1,1,0xffffffff);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    f.local_1c = 1;
    _asm jmp staff26_test
staff26_increment:
    _asm inc dword ptr [ebp - 0x18]
staff26_test:
    _asm mov eax, dword ptr [ebp - 0x18]
    _asm cmp dword ptr DAT_0057b2ea, eax
    _asm jle staff26_done
    if ((&DAT_0069eb3b)[f.local_1c * 0xe78] == '\x01') {
      FUN_004cbb90(0x26,f.local_1c,1,1,0xffffffff);
    }
    _asm jmp staff26_increment
staff26_done:
    ;
  }
  FUN_004d1630();
  FUN_004bc6b0();
  FUN_00430cf0();
  FUN_0042be60();
  FUN_004bedf0();
  FUN_004724d0();
  FUN_004bf170();
  for (f.local_1c = 0; f.local_1c < 0xd; f.local_1c = f.local_1c + 1) {
    f.firstresult = FUN_004417d0(f.local_1c,f.local_8);
    f.cVar1 = (int)(char)(&DAT_006adb33)[f.firstresult * 0xae];
    for (f.local_8 = 1; f.local_8 < 3; f.local_8 = f.local_8 + 1) {
      f.iVar2 = FUN_004417d0(f.local_1c,f.local_8);
      if (f.iVar2-- != 0) {
        f.local_14 = 0;
        _asm jmp allocation_test
allocation_increment:
        _asm inc dword ptr [ebp - 0x10]
allocation_test:
        _asm mov eax, dword ptr [ebp - 0x14]
        _asm cmp dword ptr [ebp - 0x10], eax
        _asm jge allocation_done
        f.iVar3 = (rand() * 0xc) / 0x7fff;
        if ((char)(&DAT_006adb2b)[f.iVar3 + f.iVar2 * 0xae] < '\x04') {
          ++(&DAT_006adb2b)[f.iVar3 + f.iVar2 * 0xae];
        }
        _asm jmp allocation_increment
allocation_done:
        ;
      }
    }
  }
  for (f.local_1c = 0; f.local_1c < 0xd; f.local_1c = f.local_1c + 1) {
    if (((&DAT_0069eb3b)[f.local_1c * 0xe78] == '\x01') &&
       ((&DAT_0069eb5f)[f.local_1c * 0xe78] == '\x02')) {
      *(short *)(&DAT_0069f62a + f.local_1c * 0xe78) =
           *(unsigned short *)(&DAT_0069f62a + f.local_1c * 0xe78) + 100;
      *(short *)(&DAT_0069f62c + f.local_1c * 0xe78) =
           *(unsigned short *)(&DAT_0069f62c + f.local_1c * 0xe78) + 0x3c;
    }
  }
  FUN_004c3c40(9,0,1,1,0xffffffff);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    f.local_1c = 1;
    _asm jmp staff9_test
staff9_increment:
    _asm inc dword ptr [ebp - 0x18]
staff9_test:
    _asm mov eax, dword ptr [ebp - 0x18]
    _asm cmp dword ptr DAT_0057b2ea, eax
    _asm jle staff9_done
    if ((&DAT_0069eb3b)[f.local_1c * 0xe78] == '\x01') {
      FUN_004cbb90(9,f.local_1c,1,1,0xffffffff);
    }
    _asm jmp staff9_increment
staff9_done:
    ;
  }
}
