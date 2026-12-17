// MATCH: exact
// Oracle function at virtual address 0x00406830. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_006db300;
extern char DAT_006dd4f8;
extern char DAT_006dd500;
extern char DAT_006dfb10;
extern char DAT_006e5720;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern char DAT_006e5730;
extern char DAT_006e5734;
extern char DAT_006e573c;
extern char DAT_006e5740;
extern char DAT_006e5744;
extern char DAT_006e5748;
extern char DAT_006e5750;
extern char DAT_006e5754;
extern char DAT_006e5758;
extern char DAT_006e575c;
extern int DAT_006f7350;
extern int DAT_006f7374;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0046f310(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00406830(int param_1,byte param_2)

{
  struct frame {
    int local_24;
    int iVar1;
    int iVar2;
    int local_10;
    int local_14;
    int local_18;
    uint local_c;
    uint local_8;
  } f;
  
  f.local_10 = (&DAT_006e5724)[param_1 * 0x10];
  f.iVar1 = (&DAT_006e5728)[param_1 * 0x10];
  f.iVar2 = *(int *)(&DAT_006e5748 + param_1 * 0x40);
  f.local_18 = f.local_10;
  f.local_8 = 0;
  f.local_c = 0;
  _asm cmp dword ptr [ebp + 8], -1
  _asm je control_inactive
  _asm mov eax, dword ptr [ebp + 8]
  _asm shl eax, 6
  _asm test byte ptr DAT_006e575c[eax], 1
  _asm je control_active
control_inactive:
  _asm jmp function_end
control_active:
  if (((*(int *)(&DAT_006e5720 + param_1 * 0x40) != 4) &&
      (*(int *)(&DAT_006e5720 + param_1 * 0x40) != 9)) &&
     (*(int *)(&DAT_006e5720 + param_1 * 0x40) != 10)) {
    _asm test byte ptr [ebp + 0xc], 0x40
    _asm je pressed_state_clear
    f.local_14 = *(int *)(&DAT_006e5740 + param_1 * 0x40);
    f.local_8 = 1;
    f.local_c = 1;
    _asm jmp pressed_state_done
pressed_state_clear:
    f.local_14 = *(int *)(&DAT_006e5744 + param_1 * 0x40);
pressed_state_done:
    if (((*(int *)(&DAT_006e5720 + param_1 * 0x40) == 8) ||
        (*(int *)(&DAT_006e5720 + param_1 * 0x40) == 0x10)) ||
       (*(int *)(&DAT_006e5720 + param_1 * 0x40) == 0x20)) {
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x14,0x14,&DAT_006db300);
      _asm test byte ptr [ebp + 0xc], 4
      _asm je first_border_needed
      _asm jmp function_end
first_border_needed:
      FUN_0044d670((&DAT_006e5724)[param_1 * 0x10],(&DAT_006e5728)[param_1 * 0x10],
                   *(undefined4 *)(&DAT_006e5758 + param_1 * 0x40),
                   *(int *)(&DAT_006e5730 + param_1 * 0x40) + 1);
      return;
    }
    else if ((*(int *)(&DAT_006e5720 + param_1 * 0x40) == 2) &&
       (*(int *)(&DAT_006e5748 + param_1 * 0x40) == -2)) {
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x20,0x20,&DAT_006dfb10);
      _asm test byte ptr [ebp + 0xc], 4
      _asm je second_border_needed
      _asm jmp function_end
second_border_needed:
      FUN_0044d670((&DAT_006e5724)[param_1 * 0x10],(&DAT_006e5728)[param_1 * 0x10],
                   *(undefined4 *)(&DAT_006e5758 + param_1 * 0x40),
                   *(int *)(&DAT_006e5730 + param_1 * 0x40) + 1);
      return;
    }
    else if (*(int *)(&DAT_006e5720 + param_1 * 0x40) == 3) {
      _asm test byte ptr [ebp + 0xc], 4
      _asm je type3_unpressed
      FUN_0046f310(param_1,*(undefined4 *)(&DAT_006e573c + param_1 * 0x40),
                   &DAT_006dd500 + param_1 * 0x32,
                   *(undefined4 *)(&DAT_006e5740 + param_1 * 0x40));
      _asm jmp type3_done
type3_unpressed:
      FUN_0046f310(param_1,*(undefined4 *)(&DAT_006e573c + param_1 * 0x40),
                   &DAT_006dd500 + param_1 * 0x32,*(uint *)(&DAT_006e5740 + param_1 * 0x40) | 2);
type3_done:
      _asm jmp function_end
    }
    if (*(int *)(&DAT_006e5734 + param_1 * 0x40) == 0) {
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x20,0x20,&DAT_006dfb10);
      f.local_14 = f.local_14 + 1;
      if (0 < f.iVar2) {
        for (f.local_24 = 0; f.local_24 < f.iVar2; f.local_24 = f.local_24 + 1) {
          f.local_10 = f.local_10 + 0x20;
          FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x20,0x20,&DAT_006dfb10);
        }
      }
      f.local_14 = f.local_14 + 1;
      f.local_10 = f.local_10 + 0x20;
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x20,0x20,&DAT_006dfb10);
    }
    else if (*(int *)(&DAT_006e5720 + param_1 * 0x40) == -0x8000) {
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x14,0x14,DAT_006f7350);
    }
    else {
      FUN_004097f0(f.local_14,f.local_10,f.iVar1,0x3c,0x2c,DAT_006f7374);
    }
    DAT_006dd4f8 = 0xb;
    if (*(int *)(&DAT_006e5720 + param_1 * 0x40) == 2) {
      f.local_18 = f.local_18 + 0x28;
      FUN_004039a0(&DAT_006dd500 + param_1 * 0x32,f.local_18,f.iVar1 + 8,0xb);
    }
    else {
      f.local_18 = *(int *)(&DAT_006e573c + param_1 * 0x40) + f.local_8;
      FUN_004039a0(&DAT_006dd500 + param_1 * 0x32,f.local_18,
                   (&DAT_006e5728)[param_1 * 0x10] + f.local_c + 8,0xb);
    }
    if (*(int *)(&DAT_006e5750 + param_1 * 0x40) != 0) {
      FUN_00405530(*(int *)(&DAT_006e5754 + param_1 * 0x40) + f.local_18 + -1,
                   (&DAT_006e5728)[param_1 * 0x10] + f.local_c + 0x13,
                   (*(int *)(&DAT_006e5750 + param_1 * 0x40) | 0) +
                   *(int *)(&DAT_006e5754 + param_1 * 0x40) + f.local_18 + -1,
                   (&DAT_006e5728)[param_1 * 0x10] + f.local_c + 0x13,10);
      FUN_00405530(*(int *)(&DAT_006e5754 + param_1 * 0x40) + f.local_18,
                   (&DAT_006e5728)[param_1 * 0x10] + f.local_c + 0x14,
                   (*(int *)(&DAT_006e5750 + param_1 * 0x40) | 0) +
                   *(int *)(&DAT_006e5754 + param_1 * 0x40) + f.local_18,
                   (&DAT_006e5728)[param_1 * 0x10] + f.local_c + 0x14,0xb);
    }
  }
  _asm test byte ptr [ebp + 0xc], 4
  _asm je final_border_needed
  _asm jmp function_end
final_border_needed:
  FUN_0044d670((&DAT_006e5724)[param_1 * 0x10],(&DAT_006e5728)[param_1 * 0x10],
               *(undefined4 *)(&DAT_006e5758 + param_1 * 0x40),
               *(int *)(&DAT_006e5730 + param_1 * 0x40) + 1);
function_end:
  ;
}
