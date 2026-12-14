// MATCH: exact
// Oracle function at virtual address 0x0041fa00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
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

extern char DAT_0069d256;
extern char DAT_0069d25a;
extern char DAT_0069d278;
extern char DAT_0069dc00;
extern int DAT_0069dc04;
extern int DAT_0069dc08;
extern char DAT_0069dc10;
extern char DAT_0069dc14;
extern int DAT_0069dc16;
extern int DAT_0069dc1a;
extern char DAT_0069ded0;
extern char DAT_006ac4f4;
extern char DAT_006ac4f8;
extern char DAT_006ac516;
extern char DAT_006ace60;
extern int DAT_006ace64;
extern int DAT_006ace68;
extern char DAT_006ace70;
extern int DAT_006ace74;
extern int DAT_006ace78;
extern char DAT_006ad130;
extern char DAT_006ad164;
extern char DAT_006ad168;
extern char DAT_006ad186;
extern char DAT_006adad0;
extern int DAT_006adad4;
extern int DAT_006adad8;
extern char DAT_006adae0;
extern int DAT_006adae4;
extern int DAT_006adae8;
extern short DAT_006adb1c;
extern char DAT_006b10e0;
extern char DAT_006aceb0;
extern char DAT_0069dc50;
extern char DAT_006b30e0;
extern char DAT_006b1360;
extern char DAT_006b3360;
extern char DAT_006b3940;
extern char DAT_006b3d44;
extern char DAT_006b3d48;
extern char DAT_006b3d66;
extern char DAT_006b46b0;
extern int DAT_006b46b4;
extern int DAT_006b46b8;
extern char DAT_006b46c0;
extern int DAT_006b46c4;
extern int DAT_006b46c8;
extern short DAT_006dc7e0;
extern char DAT_006e9328;
extern short _DAT_0069dc0e;
extern short _DAT_006ace6e;
extern short _DAT_006adade;
extern short _DAT_006b46be;
int FUN_004075d0(void);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int rand();
int strcpy();


void FUN_0041fa00(void)

{
  int iVar1;
  
  switch(DAT_006e9328) {
  case 4:
    iVar1 = FUN_00441650((int)DAT_006dc7e0);
    _DAT_006b46be = (short)((rand() * 0x14) / 0x7fff + 0x14);
    DAT_006b46b0 = 0x20;
    DAT_006b46b4 = *(undefined4 *)(&DAT_006b3d66 + iVar1 * 0x4c);
    DAT_006b46c4 = *(undefined4 *)(&DAT_006b3d44 + iVar1 * 0x4c);
    DAT_006b46c8 = *(undefined4 *)(&DAT_006b3d48 + iVar1 * 0x4c);
    DAT_006b46c0 = (undefined1)((rand() << 2) / 0x7fff);
    DAT_006b46b8 = 1;
    FUN_004075d0();
    strcpy(&DAT_006b10e0 + 0x280,&DAT_006b3940 + DAT_006adb1c * 0x14);
    break;
  case 5:
    iVar1 = FUN_004416b0((int)DAT_006dc7e0);
    _DAT_006ace6e = (short)((rand() * 0x14) / 0x7fff + 0x14);
    DAT_006ace60 = 0x20;
    DAT_006ace64 = *(undefined4 *)(&DAT_006ac516 + iVar1 * 0x4c);
    DAT_006ace74 = *(undefined4 *)(&DAT_006ac4f4 + iVar1 * 0x4c);
    DAT_006ace78 = *(undefined4 *)(&DAT_006ac4f8 + iVar1 * 0x4c);
    DAT_006ace70 = (undefined1)((rand() << 2) / 0x7fff);
    DAT_006ace68 = 1;
    FUN_004075d0();
    strcpy(&DAT_006aceb0 + 0x280,&DAT_006b3940 + DAT_006adb1c * 0x14);
    break;
  case 6:
    iVar1 = FUN_00441710((int)DAT_006dc7e0);
    _DAT_006adade = (short)((rand() * 0x14) / 0x7fff + 0x14);
    DAT_006adad0 = 0x20;
    DAT_006adad4 = *(undefined4 *)(&DAT_006ad186 + iVar1 * 0x4c);
    DAT_006adae4 = *(undefined4 *)(&DAT_006ad164 + iVar1 * 0x4c);
    DAT_006adae8 = *(undefined4 *)(&DAT_006ad168 + iVar1 * 0x4c);
    DAT_006adae0 = (undefined1)((rand() << 2) / 0x7fff);
    DAT_006adad8 = 1;
    FUN_004075d0();
    strcpy(&DAT_0069dc50 + 0x280,&DAT_006b3940 + DAT_006adb1c * 0x14);
    break;
  case 7:
    iVar1 = FUN_00441770((int)DAT_006dc7e0);
    _DAT_0069dc0e = (short)((rand() * 0x14) / 0x7fff + 0x14);
    DAT_0069dc00 = 0x20;
    DAT_0069dc04 = *(undefined4 *)(&DAT_0069d278 + iVar1 * 0x4e);
    DAT_0069dc16 = *(undefined4 *)(&DAT_0069d256 + iVar1 * 0x4e);
    DAT_0069dc1a = *(undefined4 *)(&DAT_0069d25a + iVar1 * 0x4e);
    DAT_0069dc14 = 1;
    DAT_0069dc10 = (undefined1)((rand() << 2) / 0x7fff);
    DAT_0069dc08 = 1;
    FUN_004075d0();
    strcpy(&DAT_006b30e0 + 0x280,&DAT_006b3940 + DAT_006adb1c * 0x14);
    break;
  }
}
