// MATCH: exact
// Oracle function at virtual address 0x0052e2d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern unsigned char DAT_0064604f;
extern char DAT_00662c80;
extern unsigned char DAT_0066dc37;
int FUN_004a0a20(int param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);

void FUN_0052e2d0(void)

{
  struct frame {
    int local_174;
    byte local_170;
    undefined1 local_16f [351];
    undefined1 *local_10;
    int local_c;
    undefined *local_8;
  } f;
  
  f.local_10 = f.local_16f;
  if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && (DAT_0066dc37 == '\x05')) {
    f.local_170 = '\0';
    for (f.local_174 = 0; f.local_174 < 0x1a; f.local_174 = f.local_174 + 1) {
      f.local_c = FUN_004a0a20(f.local_174);
      if (*(short *)(f.local_c * 0x606 + 0xc + DAT_00638ba8) == f.local_174) {
      f.local_8 = &DAT_00662c80 +
                f.local_c * 0x438 +
                ((uint)*(byte *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8) - 1) * 3 * 4;
      *f.local_10 = (undefined1)f.local_c;
      f.local_10 = f.local_10 + 1;
      *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 0x1a + DAT_00638ba8);
      f.local_10 = f.local_10 + 1;
      *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8);
      f.local_10 = f.local_10 + 1;
      if ((*(short *)(f.local_8 + 4) == *(short *)(f.local_8 + 6)) &&
         ((*(short *)(f.local_8 + 4) == 0 && (1 < *(byte *)(f.local_c * 0x606 + 0x21 + DAT_00638ba8)))))
      {
        *f.local_10 = 0x85;
        f.local_10 = f.local_10 + 1;
      }
      else {
        *f.local_10 = *(undefined1 *)(f.local_c * 0x606 + 6 + DAT_00638ba8);
        f.local_10 = f.local_10 + 1;
      }
      *f.local_10 = f.local_8[2];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[4];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[6];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = f.local_8[8];
      f.local_10 = f.local_10 + 1;
      *f.local_10 = (char)(*(short *)(f.local_8 + 8) >> 8);
      f.local_10 = f.local_10 + 1;
      f.local_170++;
      }
      else {
        goto first_scan_done;
      }
    }
first_scan_done:
    for (f.local_174 = 1; (DAT_0057b2ea + 0) > f.local_174; f.local_174 = f.local_174 + 1) {
      if ((((uint)DAT_0064604f + 0) & (1 << *(&f.local_174))) != 0) {
        FUN_00506c40(0x43,0,f.local_174,0,&f.local_170,(int)f.local_10 - (int)&f.local_170);
      }
    }
  }
}
