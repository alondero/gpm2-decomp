// MATCH: exact
// Oracle function at virtual address 0x004fc400. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define rand rand_hidden
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef atoi
#undef rand
#undef strcpy
#undef strrchr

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_00690a10;
extern char DAT_00690bd2;
extern char DAT_00692fac;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069ec05;
extern unsigned char DAT_0069ec08;
extern char DAT_0069ec0c;
extern char DAT_0069ec0d;
extern char DAT_0069f628;
extern char DAT_0069f62a;
extern char DAT_0069f62c;
extern char DAT_0069f6f6;
extern char DAT_0069f702;
extern char DAT_0069f708;
extern char DAT_0069f70a;
extern char DAT_0069f70c;
extern char DAT_0069f710;
extern char DAT_0069f966;
extern unsigned char DAT_006adb22;
extern char DAT_006adb2c;
extern char DAT_006adb2f;
extern char DAT_006adb40;
extern char DAT_006b47d6;
extern char DAT_006b47fa;
extern char DAT_006b4804;
extern short DAT_006dc7e0;
extern int DAT_00713d40;
extern int DAT_0071760c;
extern int DAT_0071b33c;
int FUN_0046ed50(int param_1,int param_2);
int FUN_00487760(void);
undefined4 FUN_004c3230(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
int FUN_004ce400(int first, int second, int index);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_004fb610();
int FUN_00509e50(int param_1);
int atoi();
int rand();
int strcpy();
int strrchr();

void FUN_004fc400(int param_1)

{
  struct {
    char *cache;
    int counter;
    int flag;
    char text [200];
    uint local_18;
    short *rec;
    undefined2 *out;
    short *rowptr;
    int car;
  } f;
  
  FUN_00487760();
  DAT_0066e508 = DAT_0066e508 | 0x20;
  for (f.counter = 0; f.counter < DAT_0071760c; f.counter = f.counter + 1) {
    *(uint *)(&DAT_00692fac + f.counter * 0x40) =
         *(uint *)(&DAT_00692fac + f.counter * 0x40) & 0xfffffffc;
  }
  FUN_004f7d80(DAT_0071b33c,DAT_00713d40);
  FUN_00487760();
  f.rec = (short *)(&DAT_0069eb30 + (int)DAT_006dc7e0 * 0xe78 +
                    *(short *)(&DAT_0069f966 + (int)DAT_006dc7e0 * 0xe78) * 0x34 + 0xbc6);
  ((char *)f.rec)[0xc] = 0;
  f.out = (undefined2 *)((char *)f.rec + 0x1a);
  *f.rec = *(short *)(DAT_0058a5f8 * 0x606 + 0x22 + DAT_00638ba8);
  f.car = (int)*f.rec;
  strcpy(f.text,(char *)(&DAT_0069eb30 + (int)DAT_006dc7e0 * 0xe78 + DAT_0058a5fc * 0x42 + 0xafe));
  f.cache = strrchr(f.text,0x5c);
  if (f.cache == (char *)0x0) {
    f.cache = strrchr(f.text,0x3a);
    if (f.cache == (char *)0x0) {
      strcpy((char *)f.rec + 2,f.text);
    }
  }
  if (f.cache != (char *)0x0) {
    strcpy((char *)f.rec + 2,f.cache + 1);
  }
  f.cache = strrchr((char *)f.rec + 2,0x2e);
  if (f.cache != (char *)0x0) {
    *f.cache = '\0';
  }
  f.rec[9] = *(short *)(&DAT_00638818 + DAT_0058a5f8 * 0xe);
  f.rec[10] = *(short *)(&DAT_0063881a + DAT_0058a5f8 * 0xe);
  f.rec[0xb] = *(short *)(&DAT_0063881c + DAT_0058a5f8 * 0xe);
  f.rec[0x15] = (short)param_1;
  if (*(int *)(&DAT_006b4804 + DAT_0058a5fc * 0x90 + (int)DAT_006dc7e0 * 0x1b0) != 0) {
    *f.out = 0x2723;
    f.out = f.out + 2;
  }
  if (param_1 != 0) {
    f.local_18 = (uint)(byte)(&DAT_0069ec0c)[(int)DAT_006dc7e0 * 0xe78];
    (&DAT_0069ec05)[(int)DAT_006dc7e0 * 0xe78 + f.local_18] =
         (&DAT_0069ec05)[(int)DAT_006dc7e0 * 0xe78 + f.local_18] + '\x04';
    FUN_0046ed50((int)DAT_006dc7e0,(&DAT_006adb22)[f.car * 0xae]);
    switch(f.local_18) {
    case 1:
      if (((byte)(&DAT_0069ec0d)[(int)DAT_006dc7e0 * 0xe78] > 10) &&
          ((rand() * 3) / 0x7fff == 0)) {
        *f.out = 0x3b40;
      }
      else {
        *f.out = 0x3b41;
      }
      f.out = f.out + 2;
      break;
    case 2:
      if (((rand() * 10) / 0x7fff == 0) &&
          (0x1e < (byte)(&DAT_0069ec0d)[(int)DAT_006dc7e0 * 0xe78])) {
        if ((char)(&DAT_006adb2c)[f.car * 0xae] < '\x04') {
          (&DAT_006adb2c)[f.car * 0xae]++;
        }
        *f.out = 0x3b42;
      }
      else {
        *f.out = 0x3b43;
      }
      f.out = f.out + 2;
      break;
    case 3:
      if (((rand() * 10) / 0x7fff == 0) ||
          ((&DAT_0069ec08)[(int)DAT_006dc7e0 * 0xe78] != '\0')) {
        *f.out = 0x3b44;
      }
      else {
        *f.out = 0x3b45;
      }
      f.out = f.out + 2;
      break;
    case 4:
      if ((rand() * 10) / 0x7fff == 0) {
        if ((char)(&DAT_006adb2f)[f.car * 0xae] < '\x04') {
          (&DAT_006adb2f)[f.car * 0xae]++;
        }
        *f.out = 0x3b49;
      }
      else {
        *f.out = 0x3b4a;
      }
      f.out = f.out + 2;
      break;
    case 5:
      if (((byte)(&DAT_0069ec0d)[(int)DAT_006dc7e0 * 0xe78] < 10) ||
          ((rand() * 2) / 0x7fff == 0)) {
        *f.out = 0x3b4c;
      }
      else {
        *f.out = 0x3b4b;
      }
      f.out = f.out + 2;
    default:
      break;
    }
  }
  for (f.counter = 0; f.counter < 0x13; f.counter = f.counter + 1) {
    if ((FUN_004ce400((int)DAT_006dc7e0,DAT_0058a5fc,f.counter) != 0) &&
        ((byte)(&DAT_006b47d6)[f.counter + (int)DAT_006dc7e0 * 0x1b0 + DAT_0058a5fc * 0x90] == '\0')) {
      *f.out = 0x2724;
      *(short *)(f.out + 1) = (short)f.counter;
      f.out = f.out + 2;
      f.counter = 100;
      break;
    }
  }
  if ((*(ushort *)(&DAT_006adb40 + f.car * 0xae) != 0) &&
      (0x32 < atoi(&DAT_00690a10 + 0x1c2))) {
    *f.out = 0x2725;
    f.out = f.out + 2;
  }
  f.flag = 0;
  if (0 < *(short *)(&DAT_0069f966 + (int)DAT_006dc7e0 * 0xe78)) {
    f.flag = 1;
    for (f.counter = 0; f.counter < *(short *)(&DAT_0069f966 + (int)DAT_006dc7e0 * 0xe78);
         f.counter = f.counter + 1) {
      f.rowptr = (short *)((char *)((int (*)[926])0)[(int)DAT_006dc7e0] + f.counter * 0x34 + (int)&DAT_0069eb30 + 0xbd4);
      if (FUN_004c3230(0,(int)f.rec[9],(int)f.rec[10],(int)f.rec[0xb],0,
                       (int)f.rowptr[2],(int)f.rowptr[3],(int)f.rowptr[4]) != 0) {
      }
      else {
        f.flag = 0;
      }
    }
  }
  if (f.flag == 1) {
    *f.out = 0x2726;
    f.out = f.out + 2;
  }
  if (*(short *)(&DAT_006b47fa + DAT_0058a5fc * 0x90 + (int)DAT_006dc7e0 * 0x1b0) ==
      *(short *)(&DAT_0069f628 + (int)DAT_006dc7e0 * 0xe78)) {
    if (*(ushort *)(&DAT_0069f62a + (int)DAT_006dc7e0 * 0xe78) < 300) {
      *f.out = 0x2727;
    }
    else {
      *f.out = 0x2728;
    }
    f.out = f.out + 2;
  }
  else {
    if (*(ushort *)(&DAT_0069f62c + (int)DAT_006dc7e0 * 0xe78) < 100) {
      *f.out = 0x272a;
    }
    else {
      *f.out = 0x2729;
    }
    f.out = f.out + 2;
  }
  ((char *)f.rec)[0xc] = (char)((int)f.out - (int)((char *)f.rec + 0x1a) >> 2);
  ++*(short *)(&DAT_0069f966 + (int)DAT_006dc7e0 * 0xe78);
  FUN_004fb610();
  FUN_00509e50(0x7f00);
}
