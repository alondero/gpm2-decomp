// MATCH: exact
// Oracle function at virtual address 0x00461b80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb6d;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00461de0(int param_1);
int FUN_00461ed0(int param_1);
int FUN_00462050(int param_1,int param_2);

void FUN_00461b80(void)

{
  struct {
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int iVar1;
    int local_14;
    int local_10;
    int iVar3;
    int local_8;
  } fr;
  
  fr.local_8 = DAT_0069c994;
  fr.iVar1 = DAT_0069c998;
  fr.local_14 = 0;
  if (DAT_0069c994 == 0) {
    FUN_0040bd30(0x45);
  }
  else {
    FUN_0040bd30(0x41);
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x3b0d,&DAT_006dace0,0xff);
  fr.slot0 = &DAT_006dace0;
  fr.iVar3 = FUN_004039a0(fr.slot0,0x1e,0x41,4);
  LoadStringA(DAT_006f7348,0x1d66,&DAT_006dace0,0xff);
  fr.slot1 = &DAT_006dace0;
  FUN_004039a0(fr.slot1,fr.iVar3 + 8,0x41,6);
  for (fr.local_10 = 0; fr.local_10 < (&fr.iVar1)[0]; fr.local_10 = fr.local_10 + 1, fr.local_8 = fr.local_8 + 1) {
    if ((((fr.local_8 != 8) && (fr.local_8 != 9)) && (fr.local_8 != 10)) && (fr.local_8 != 0x10)) {
      FUN_00462050(fr.local_14,0);
      DAT_006dd4f8 = 100;
      FUN_004039a0((&PTR_s_Electrical_System_0071d330)[fr.local_8],0x32,fr.local_14 * 0x14 + 0x91,0);
      FUN_004091c0(min((&DAT_0069eb6d)[DAT_006dc7e0 * 0xe78 + fr.local_8],9),0x1e,fr.local_14 * 0x14 + 0x8f,0x10,0x10,DAT_006f7344);
      fr.local_14 = fr.local_14 + 1;
    }
  }
DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1d63,&DAT_006dace0,0xff);
  fr.slot2 = &DAT_006dace0;
  FUN_004039a0(fr.slot2,0x1e,0x55,0);
  LoadStringA(DAT_006f7348,0x1d64,&DAT_006dace0,0xff);
  fr.slot3 = &DAT_006dace0;
  FUN_004039a0(fr.slot3,0x1e,0x65,0);
  LoadStringA(DAT_006f7348,0x1d65,&DAT_006dace0,0xff);
  fr.slot4 = &DAT_006dace0;
  FUN_004039a0(fr.slot4,0x1e,0x75,0);
  FUN_00461de0(0);
  FUN_00461ed0(0);
}
