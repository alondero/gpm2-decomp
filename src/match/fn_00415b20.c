// MATCH: exact
// Oracle function at virtual address 0x00415b20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0069c998;
extern char DAT_0069ec20;
extern unsigned char DAT_006adb22;
extern char DAT_006adb36;
extern char DAT_006b3d28;
extern unsigned char DAT_006b7588;
extern short DAT_006dc7e0;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_004159b0(void);
int FUN_0042b430(void);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044ea90(int a1);
int FUN_0044ead0(int a1);
int FUN_005022a0(int param_1, int param_2, int param_3);

void FUN_00415b20(void)

{
  struct {
    int first;
    int second;
  } f;
#define first f.first
#define second f.second
  
  switch(DAT_00715090) {
  case 0:
    if (DAT_006b7588 == DAT_0069c998) {
      FUN_00406e20(0);
      if (DAT_0057b2ee != 0) {
        FUN_0044ead0(0);
      }
    }
    else {
      DAT_006b3d28 = 1;
      FUN_00406e20(4);
      first = *(undefined4 *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 0x40000000 - 0x40000000) * 4);
      *(undefined4 *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + (DAT_0069c998 + 0x40000000 - 0x40000000) * 4) =
           *(undefined4 *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + ((uint)DAT_006b7588 + 0x40000000 - 0x40000000) * 4);
      *(undefined4 *)(&DAT_0069ec20 + (int)DAT_006dc7e0 * 0xe78 + ((uint)DAT_006b7588 + 0x40000000 - 0x40000000) * 4) = first;
      first = FUN_004417d0((int)DAT_006dc7e0,DAT_006b7588) + -1;
      second = FUN_004417d0((int)DAT_006dc7e0,DAT_0069c998) + -1;
      (&DAT_006adb22)[second * 0xae] = DAT_006b7588;
      (&DAT_006adb22)[first * 0xae] = (undefined1)DAT_0069c998;
      if ((int)(uint)DAT_006b7588 < (int)DAT_0069c998) {
        if ((char)(&DAT_006adb36)[second * 0xae] < '\x04') {
          (&DAT_006adb36)[second * 0xae]++;

        }
        if ('\0' < (char)(&DAT_006adb36)[first * 0xae]) {
          ((&DAT_006adb36)[first * 0xae])--;
        }
      }
      else {
        if ((char)(&DAT_006adb36)[first * 0xae] < '\x04') {
          (&DAT_006adb36)[first * 0xae]++;

        }
        if ('\0' < (char)(&DAT_006adb36)[second * 0xae]) {
          ((&DAT_006adb36)[second * 0xae])--;
        }
      }
      if (((char)(&DAT_006adb36)[first * 0xae] < '\0') ||
         ('\n' < (char)(&DAT_006adb36)[first * 0xae])) {
        (&DAT_006adb36)[first * 0xae] = 0;
      }
      else if ('\x04' < (char)(&DAT_006adb36)[first * 0xae]) {
        (&DAT_006adb36)[first * 0xae] = 4;
      }
      if (DAT_0057b2ee != 0) {
        if (DAT_0057b2e6 != 0) {
        }
      }
      FUN_005022a0(first,0xb,1);
      FUN_005022a0(second,0xb,0xffffffff);
      FUN_0042b430();
      FUN_0044ea90(0);
    }
    break;
  default:
    if ((DAT_00715090 != 3) || (FUN_004417d0((int)DAT_006dc7e0,2) != 0)) {
      DAT_006b7588 = DAT_00715090 - 1;
      FUN_004159b0();
      FUN_00407470();
    }
    break;
  }
}
