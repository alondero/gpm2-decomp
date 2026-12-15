// MATCH: exact
// Oracle function at virtual address 0x004e8470. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short DAT_00716120;
extern char s_general_edy_0071aff8[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_004dee50(void);
int FUN_004e85a0(void);
int FUN_004e9040(void);
int FUN_004e9750(void);
int FUN_004e9f30(void);
int FUN_004ea7b0(void);

void FUN_004e8470(undefined4 param_1)

{
  struct {
    int message;
    int title;
  } f;

  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_general_edy_0071aff8,DAT_006dc704,0x7bc0);
  DAT_0069c994 = (int)(short)DAT_006dc7e0;
  switch(param_1) {
  case 0:
    FUN_004e9040();
    break;
  case 1:
    FUN_004e9750();
    break;
  case 2:
    FUN_004e9f30();
    break;
  case 3:
    if ((int)(short)DAT_00716120 == 0x7cc) {
      LoadStringA(DAT_006f7348,0x9c5,&DAT_006e8a00,0xff);
      f.title = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x1b92,&DAT_006dace0,0xff);
      f.message = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.message,f.title,0x30);
    }
    else {
      DAT_00645d02 = 0xffff;
      FUN_004dee50();
    }
    break;
  case 4:
    FUN_004e85a0();
    break;
  case 5:
    FUN_004ea7b0();
    break;
  }
}
