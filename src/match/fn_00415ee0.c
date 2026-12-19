// MATCH: exact
// Oracle function at virtual address 0x00415ee0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069c998;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(int param_1);
int FUN_00416180(void);
int FUN_00416490(void);
undefined4 FUN_0042af30(uint param_1);
int FUN_004417d0(uint param_1,uint param_2);

void FUN_00415ee0(void)

{
  struct frame {
    char *text4;
    char *text3;
    char *text2;
    char *text1;
    char *text0;
    int local_14;
    int bVar1;
    int local_c;
    int iVar2;
  } f;
  
  f.local_14 = 0;
  f.bVar1 = 0;
  DAT_006b7588 = DAT_006dc7e0 == 0;
  DAT_006b7575 = (char)DAT_0069c998;
  do {
    f.iVar2 = FUN_004417d0(DAT_006b7588,DAT_006b7575);
    if ((f.iVar2 != 0) && (FUN_0042af30(f.iVar2) == 0)) {
      f.bVar1 = 1;
    }
    if (!f.bVar1) {
      DAT_006b7575++;
      if (DAT_006b7575 == 3) {
        DAT_006b7575 = 0;
        DAT_006b7588++;
        if (DAT_006b7588 >= 13) {
          DAT_006b7588 = 0;
        }
      }
    }
  } while (!f.bVar1);
  LoadStringA(DAT_006f7348,0x1914,&DAT_006dace0,0xff);
  f.text0 = &DAT_006dace0;
  FUN_00405b30(f.text0,0,0,1,(void *)FUN_00416180,(void *)FUN_00416490);
  LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
  f.text1 = &DAT_006dace0;
  FUN_00405f00(0,f.text1,0,0,2,0x6f,1,0,0x4100);
  LoadStringA(DAT_006f7348,0x1ef1,&DAT_006dace0,0xff);
  f.text2 = &DAT_006dace0;
  FUN_00405f00(0,f.text2,0,0,2,0x66,2,0,0x5000);
  LoadStringA(DAT_006f7348,0x200b,&DAT_006dace0,0xff);
  f.text3 = &DAT_006dace0;
  FUN_00405f00(0,f.text3,0,0,2,0x72,1,0,0x6000);
  LoadStringA(DAT_006f7348,0x2738,&DAT_006dace0,0xff);
  f.text4 = &DAT_006dace0;
  FUN_00405f00(0,f.text4,0x10e,0,3,0x65,1,0,0x4000);
  f.local_c = DAT_006be744 + 0x1c;
  for (; f.local_14 < 0xd; f.local_14 = f.local_14 + 1) {
    if (((DAT_006dc7e0 + 0) != f.local_14) && ((&DAT_0069eb3b)[f.local_14 * 0xe78] != '\x02')) {
      FUN_00406630(f.local_14,0xb0,f.local_c,400,0x10);
      f.local_c = f.local_c + 0x10;
    }
  }
  FUN_00406770(0);
}
