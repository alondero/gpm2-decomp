// MATCH: exact
// Oracle function at virtual address 0x00528120. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short DAT_0064604a;
extern char DAT_00661140;
extern unsigned char DAT_0066e54b;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069f621;
extern char DAT_006adb20;
extern short DAT_006b1ca0;
extern short DAT_006b1ca2;
extern char DAT_006b1ca4;
extern short DAT_006b1cb2;
extern short DAT_006b1fac;
extern char DAT_006dace0;
extern int DAT_006f7348;
undefined * FUN_004087b0(int param_1);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
undefined4 FUN_004c3230(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
int FUN_00528070(int param_1,int param_2,undefined4 param_3);
int sprintf();
int strcpy();

void FUN_00528120(void)

{
  
  struct frame {
    int tt;
    int gg;
    int ww;
    int jj;
    int mm;
    int pp;
    int local_e0;
    int local_dc;
    int local_d8;
    int bVar1;
    int local_d0;
    char local_cc[200];
  } f;

  f.bVar1 = false;
  f.local_cc[0] = '\0';
  f.local_dc = 0;
  for (; (f.local_dc < 0xe && (!f.bVar1)); f.local_dc = f.local_dc + 1) {
    if ((&DAT_0069eb3b)[f.local_dc * 0xe78] == '\x01') {
      f.local_e0 = 0;
      for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
        f.local_d0 = (int)(char)(&DAT_0069f621)[f.local_dc * 0xe78 + f.local_e0];
        if (0 <= f.local_d0) {
          if (((*(short *)(f.local_d0 * 0x606 + 0x5a8 + DAT_00638ba8) == 0) &&
              (*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) < 0x1e)) &&
             ((&DAT_006b1cb2)[*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) * 0xd] == 2)) {
            LoadStringA(DAT_006f7348,0x2702,&DAT_006dace0,0xff);
            f.pp = (int)&DAT_006dace0;
            sprintf(f.local_cc,f.pp,FUN_004087b0((int)*(short *)(f.local_d0 * 0x606 + 0x22 + DAT_00638ba8)));
            *(undefined2 *)(f.local_d0 * 0x606 + 0x5a8 + DAT_00638ba8) = 1;
            f.bVar1 = true;
          }
          else if ((*(short *)(f.local_d0 * 0x606 + 0x5aa + DAT_00638ba8) <
                    *(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8)) &&
                  (*(short *)(f.local_d0 * 0x606 + 0x5aa + DAT_00638ba8) != 9999)) {
            LoadStringA(DAT_006f7348,0x2706,&DAT_006dace0,0xff);
            f.mm = (int)&DAT_006dace0;
            sprintf(f.local_cc,f.mm,FUN_004087b0((int)*(short *)(f.local_d0 * 0x606 + 0x22 + DAT_00638ba8)));
            f.bVar1 = true;
          }
          else if ((*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) <
                    *(short *)(f.local_d0 * 0x606 + 0x5aa + DAT_00638ba8)) &&
                  (*(short *)(f.local_d0 * 0x606 + 0x5aa + DAT_00638ba8) != 9999)) {
            LoadStringA(DAT_006f7348,0x2705,&DAT_006dace0,0xff);
            f.jj = (int)&DAT_006dace0;
            sprintf(f.local_cc,f.jj,FUN_004087b0((int)*(short *)(f.local_d0 * 0x606 + 0x22 + DAT_00638ba8)));
            f.bVar1 = true;
          }
          else {
            if ((FUN_004c3230(0,(int)*(short *)(&DAT_00638818 + f.local_d0 * 0xe),
                                 (int)*(short *)(&DAT_0063881a + f.local_d0 * 0xe),
                                 (int)*(short *)(&DAT_0063881c + f.local_d0 * 0xe),0,
                                 (int)*(short *)(f.local_d0 * 0x606 + 0x5b0 + DAT_00638ba8),
                                 (int)*(short *)(f.local_d0 * 0x606 + 0x5b2 + DAT_00638ba8),
                                 (int)*(short *)(f.local_d0 * 0x606 + 0x5b4 + DAT_00638ba8)) != 0) &&
                (*(short *)(f.local_d0 * 0x606 + 0x5b0 + DAT_00638ba8) != 9999) &&
                (0 < *(byte *)(f.local_d0 * 0x606 + 0x21 + DAT_00638ba8)) &&
               ((&DAT_0066e54b)
                [((((uint)*(byte *)(f.local_d0 * 0x606 + 0x21 + DAT_00638ba8)) - 1) * 3) * 4 +
                 f.local_d0 * 0x438] == '\x01')) {
              LoadStringA(DAT_006f7348,0x2704,&DAT_006dace0,0xff);
              f.ww = (int)&DAT_006dace0;
              sprintf(f.local_cc,f.ww,FUN_004087b0((int)*(short *)(f.local_d0 * 0x606 + 0x22 + DAT_00638ba8)));
              f.bVar1 = true;
            }
          }
          if ((*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) < 0x1e) &&
             ((&DAT_006b1cb2)[*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) * 0xd] != 0)) {
            *(undefined2 *)(f.local_d0 * 0x606 + 0x5aa + DAT_00638ba8) =
                 *(undefined2 *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8);
            *(undefined2 *)(f.local_d0 * 0x606 + 0x5b0 + DAT_00638ba8) =
                 *(undefined2 *)(&DAT_00638818 + f.local_d0 * 0xe);
            *(undefined2 *)(f.local_d0 * 0x606 + 0x5b2 + DAT_00638ba8) =
                 *(undefined2 *)(&DAT_0063881a + f.local_d0 * 0xe);
            *(undefined2 *)(f.local_d0 * 0x606 + 0x5b4 + DAT_00638ba8) =
                 *(undefined2 *)(&DAT_0063881c + f.local_d0 * 0xe);
          }
        }
      }
    }
  }
  if ((3 < DAT_006b1fac) && ((&DAT_006b1ca0)[0] != DAT_0064604a)) {
    LoadStringA(DAT_006f7348,0x2707,&DAT_006dace0,0xff);
    f.gg = (int)&DAT_006dace0;
    sprintf(f.local_cc,f.gg,FUN_004087b0((int)DAT_006b1ca2));
    DAT_0064604a = DAT_006b1ca0;
    f.bVar1 = true;
    FUN_004b4010(0x49,0,9,(int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae],0,0,0);
  }
  _asm mov dword ptr [ebp - 0xd8], 0
  _asm jmp second_outer_test
second_outer_increment:
  _asm inc dword ptr [ebp - 0xd8]
second_outer_test:
  _asm cmp dword ptr [ebp - 0xd8], 0xe
  _asm jge second_scan_done
  _asm cmp dword ptr [ebp - 0xd0], 0
  _asm jne second_scan_done
  _asm mov eax, dword ptr [ebp - 0xd8]
  _asm mov ecx, eax
  _asm lea eax, [eax + eax*8]
  _asm lea eax, [ecx + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm lea eax, [eax + eax*4]
  _asm add eax, ecx
  _asm mov al, byte ptr DAT_0069eb3b[eax*4]
  _asm and eax, 0xff
  _asm cmp eax, 1
  _asm jne second_scan_done_trampoline
    f.local_e0 = 0;
    for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
      f.local_d0 = (int)(char)(&DAT_0069f621)[f.local_dc * 0xe78 + f.local_e0];
      if ((0 <= f.local_d0) &&
         ((*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) < 0x1e &&
          ((&DAT_006b1cb2)[*(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8) * 0xd] != 0)))) {
        for (f.local_d8 = 0; f.local_d8 < *(short *)(f.local_d0 * 0x606 + 0x502 + DAT_00638ba8);
            f.local_d8 = f.local_d8 + 1) {
          if (((&DAT_0069eb3b)[*(short *)(&DAT_006b1ca4 + f.local_d8 * 0x1a) * 0xe78] == '\0') &&
             (*(short *)(f.local_d0 * 0x606 + (&DAT_006b1ca0)[f.local_d8 * 0xd] * 2 + 0x5b8 +
                        DAT_00638ba8) == 0)) {
            *(undefined2 *)
             (f.local_d0 * 0x606 + (&DAT_006b1ca0)[f.local_d8 * 0xd] * 2 + 0x5b8 + DAT_00638ba8) = 1;
            LoadStringA(DAT_006f7348,0x2703,&DAT_006dace0,0xff);
            f.tt = (int)&DAT_006dace0;
            sprintf(f.local_cc,f.tt,FUN_004087b0((int)(&DAT_006b1ca2)[f.local_d8 * 0xd]),
                    FUN_004087b0((int)*(short *)(f.local_d0 * 0x606 + 0x22 + DAT_00638ba8)));
            f.bVar1 = true;
          }
        }
      }
    }
  _asm jmp second_outer_continue_jump
second_scan_done_trampoline:
  _asm jmp second_scan_done
second_outer_continue_jump:
  _asm jmp second_outer_increment
second_scan_done:
  if ((f.bVar1) && (f.local_cc[0] != '\0')) {
    strcpy(&DAT_00661140,f.local_cc);
    FUN_00528070(f.local_d0,0x1b,0);
  }
}
