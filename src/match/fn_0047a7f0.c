// MATCH: exact
// Oracle function at virtual address 0x0047a7f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned char DAT_00680394;
extern unsigned char DAT_00680395;
extern int DAT_0069c99c;
extern char DAT_0069edf2;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0047b0f0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_004d7f60(void);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
int FUN_004de790(int param_1,undefined4 param_2);

void FUN_0047a7f0(void)

{
  int iVar1;
  int ff;
  int uVar1;
  
  switch (DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
  LoadStringA(DAT_006f7348,0x69,&DAT_006e8a00,0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x241a,&DAT_006dace0,0xff);
    ff = (int)&DAT_006dace0;
    if (FUN_0044d760(DAT_006e932c,ff,iVar1,4) == 6) {
      uVar1 = *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2);
      *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = (short)DAT_0069c99c;
      FUN_0047b0f0(DAT_0067dc07,(int)DAT_006dc7e0,DAT_00680395,DAT_0067dc08,DAT_00680394);
      *(undefined2 *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = uVar1;
      ((char (*)[0xe78])&DAT_0069edf2)[DAT_006dc7e0][DAT_00680395] = 1;
      if (DAT_00645d02 == 10) {
        FUN_004d7f60();
      }
      else {
        FUN_004de790((int)DAT_006dc7e0,DAT_0069c99c);
      }
    }
    break;
  case 2:
    uVar1 = *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2);
    *(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = (short)DAT_0069c99c;
    FUN_004de2e0((int)DAT_006dc7e0,0,4,1,0,0xffffffff);
    *(undefined2 *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = uVar1;
    if (DAT_00645d02 == 10) {
      FUN_004d7f60();
    }
    else {
      FUN_004de790((int)DAT_006dc7e0,DAT_0069c99c);
    }
    break;
  }
}
