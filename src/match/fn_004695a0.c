// MATCH: exact
// Oracle function at virtual address 0x004695a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00680f70;
extern int DAT_0069c994;
extern char DAT_0069f61e;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_00717b74;
extern char DAT_00717b78;
extern char s_chasbutt_edy_00717b54[];
extern char s_colflags_edy_00717b64[];
extern char s_general_edy_00717b48[];
extern char s_helm1_edy_00717b8c[];
extern char s_redbloks_edy_00717b7c[];
extern char s_redbloks_edy_00717b98[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_0040bd00(void);
uint FUN_00414580(int param_1);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ea90(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_00469930(void);
int FUN_00469d60(void);

void FUN_004695a0(void)

{
  struct {
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int index;
    int graphics;
    int result;
  } s;
  
  DAT_006dc704 = DAT_006e8ed0;
  DAT_0069c994 = (int)DAT_006dc7e0;
  FUN_00403340(s_general_edy_00717b48,DAT_006e8ed0,0x14a0);
  FUN_00403340(s_chasbutt_edy_00717b54,DAT_006e8ed0 + 0x14a0,0x2940);
  FUN_00403340(s_colflags_edy_00717b64,DAT_006f7344 + 15000,0x1b80);
  FUN_0044e0e0(FUN_00469930,FUN_00469d60,FUN_0040bd00);
  FUN_0044e240(2,&DAT_00717b74,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044e240(2,&DAT_00717b78,0x23a,0x167,2,0x400d,1,5,0);
  LoadStringA(DAT_006f7348,0x1bfb,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_0044e240(2,s.slot0,6,0x1a3,2,0x31,0,0,0);
  LoadStringA(DAT_006f7348,0x1bfb,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  FUN_0044e240(2,s.slot1,200,0x1a3,2,0x32,0,0,0);
  LoadStringA(DAT_006f7348,0x1bfb,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_0044e240(2,s.slot2,0x1a4,0x1a3,2,0x33,0,0,0);
  LoadStringA(DAT_006f7348,0x3ae0,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_0044e240(2,s.slot3,6,0x182,2,0x71,0,0,0);
  LoadStringA(DAT_006f7348,0x3ae0,&DAT_006dace0,0xff);
  s.slot4 = &DAT_006dace0;
  FUN_0044e240(2,s.slot4,200,0x182,2,0x77,0,0,0);
  LoadStringA(DAT_006f7348,0x3ae0,&DAT_006dace0,0xff);
  s.slot5 = &DAT_006dace0;
  FUN_0044e240(2,s.slot5,0x1a4,0x182,2,0x65,0,0,0);
  s.graphics = DAT_006f7344;
  for (s.index = 0; s.index < 3; s.index = s.index + 1) {
    FUN_00403460(s_redbloks_edy_00717b7c,s.index * 0x441 + DAT_00713cf0,0x441,
                 (&DAT_0069f61e)[DAT_006dc7e0 * 0xe78 + s.index]);
    s.result = FUN_004417d0((int)DAT_006dc7e0,s.index);
    if (s.result != 0) {
      s.result = s.result - 1;
      *(int *)(&DAT_00680f70 + s.index * 4) = s.result;
      FUN_00403460(s_helm1_edy_00717b8c,s.graphics,0x1000,FUN_00414580(s.result));
      s.graphics = s.graphics + 0x1000;
    }
    else {
      FUN_00450010(s.index + 3);
      FUN_00450010(s.index + 6);
    }
  }
  FUN_00403460(s_redbloks_edy_00717b98,DAT_00713cf0 + 0x882,0x441,0x1c);
  FUN_004508b0();
  FUN_0044ea90(0);
}
