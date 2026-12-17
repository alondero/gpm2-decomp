// MATCH: exact
// Oracle function at virtual address 0x004c8680. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern short DAT_0066d26a;
extern unsigned char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a0;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006b4794;
extern unsigned char DAT_006b47f4;
extern unsigned char DAT_00715f80;
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
void FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3,...);
int FUN_004c9950(int param_1,int param_2);
void FUN_004e59b0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int rand();

void FUN_004c8680(int param_1)

{
  struct {
    int override_level;
    int not_two;
    int amount;
    int small_level;
    int session;
    int inner;
    int row;
    int candidate;
    int driver;
    int flagged;
    uint value;
  } f;

  for (f.row = 0; (DAT_0066d26a | 0) > f.row; f.row = f.row + 1) {
    if (*(byte *)(f.row * 0x606 + 0x514 + DAT_00638ba8) < 8) {
      f.flagged = 0;
      f.driver = (int)*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8);
      f.session = (uint)(byte)(&DAT_006adb22)[*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
      if ((DAT_0069cefc & *(ushort *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4))) != 0) {
        f.flagged = 1;
      }
      for (f.inner = 0; f.inner < 0x10; f.inner = f.inner + 1) {
        if (f.inner >= 10) {
          f.candidate = f.inner + 1;
        }
        else {
          f.candidate = f.inner;
        }
        FUN_0045b630(f.driver,f.session,f.candidate,0,&f.value);
        if ((byte)(&DAT_00715f80)[f.candidate] - 1 == f.value) {
          f.value = FUN_004c9950(f.driver,f.candidate);
        }
        if ((int)*(char *)((int)&DAT_0069ced4 + f.candidate) < (int)f.value) {
          f.flagged = 1;
        }
      }
      if (f.flagged != 0) {
        (&DAT_0069f2a0)[f.driver * 0xe78]++;
        f.value = (uint)(byte)(&DAT_0069f2a0)[f.driver * 0xe78];
        if (((((int)((0x13 - (uint)(byte)(&DAT_0069f2a6)[f.driver * 0xe78]) * rand()) / 0x7fff < (int)f.value) ||
             ((DAT_0069cefc & (*(ushort *)(&DAT_006b4794 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) & 4 | 0x40)) != 0)) ||
            (*(short *)(&DAT_006b47f4 + ((f.session * 9) << 4) + ((f.driver * 0x1b) << 4)) < DAT_0069cefa)) &&
           (*(byte *)(f.driver + param_1) == 0)) {
          f.amount = 0;
          f.small_level = 0;
          f.not_two = 0;
          f.override_level = 0;
          if ((f.value == 3) || (f.value == 4)) {
            f.amount = f.value * 10000;
          }
          else if (4 < (int)f.value) {
            f.amount = f.value * 100000;
          }
          if (f.value == 2) {
            f.small_level = 1;
            f.override_level = 2;
          }
          else if ((int)f.value >= 5) {
            f.small_level = 2;
            f.override_level = 2;
          }
          if ((rand() * 10) / 0x7fff > 5) {
            f.override_level = 1;
          }
          if (f.value != 2) {
            f.not_two = 1;
          }
          FUN_004c3c40(2,f.driver,1,2,f.session,f.value,f.amount,f.small_level,f.not_two,f.row,0xffffffff);
          if (((DAT_0069eb24 & 7) == 0) && ((&DAT_0069eb3b)[f.driver * 0xe78] == 0)) {
            FUN_004e59b0(0x10,f.driver,((rand() * 10) / 0x7fff) << 2);
          }
          *(undefined1 *)(f.driver + param_1) = 1;
        }
        else {
          *(undefined1 *)(f.driver + param_1) = 0;
        }
      }
    }
  }
}
