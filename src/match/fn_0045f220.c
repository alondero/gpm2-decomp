// MATCH: exact
// Oracle function at virtual address 0x0045f220. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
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

extern short DAT_00645d02;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
int FUN_0045f640(void);
int FUN_0045f690(void);
int strcat();
int strcpy();

void FUN_0045f220(void)

{
  struct {
    char *slot12;
    char *slot11;
    char *slot10;
    char *slot9;
    char *slot8;
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int unused;
    int mode;
    char local_a0[52];
    char local_6c[52];
    char local_38[52];
  } frame;

  frame.unused = 0;
  frame.mode = DAT_0069c998;
  LoadStringA(DAT_006f7348,0x1af4,&DAT_006dace0,0xff);
  frame.slot0 = &DAT_006dace0;
  strcpy(frame.local_38,frame.slot0);
  LoadStringA(DAT_006f7348,0x1af4,&DAT_006dace0,0xff);
  frame.slot1 = &DAT_006dace0;
  strcpy(frame.local_6c,frame.slot1);
  LoadStringA(DAT_006f7348,0x1af4,&DAT_006dace0,0xff);
  frame.slot2 = &DAT_006dace0;
  strcpy(frame.local_a0,frame.slot2);
  if (DAT_00645d02 == 6) {
    frame.mode = 2;
  }
  switch (frame.mode) {
  case 0:
    LoadStringA(DAT_006f7348,0x1af5,&DAT_006dace0,0xff);
    frame.slot3 = &DAT_006dace0;
    strcat(frame.local_38,frame.slot3);
    LoadStringA(DAT_006f7348,0x1af6,&DAT_006dace0,0xff);
    frame.slot4 = &DAT_006dace0;
    strcat(frame.local_6c,frame.slot4);
    break;
  case 1:
    LoadStringA(DAT_006f7348,0x1af7,&DAT_006dace0,0xff);
    frame.slot5 = &DAT_006dace0;
    strcat(frame.local_38,frame.slot5);
    LoadStringA(DAT_006f7348,0x1af6,&DAT_006dace0,0xff);
    frame.slot6 = &DAT_006dace0;
    strcat(frame.local_6c,frame.slot6);
    break;
  case 2:
    LoadStringA(DAT_006f7348,0x1af7,&DAT_006dace0,0xff);
    frame.slot7 = &DAT_006dace0;
    strcat(frame.local_38,frame.slot7);
    LoadStringA(DAT_006f7348,0x1af5,&DAT_006dace0,0xff);
    frame.slot8 = &DAT_006dace0;
    strcat(frame.local_6c,frame.slot8);
    LoadStringA(DAT_006f7348,0x1af6,&DAT_006dace0,0xff);
    frame.slot9 = &DAT_006dace0;
    strcat(frame.local_a0,frame.slot9);
    break;
  }
  LoadStringA(DAT_006f7348,0x1af8,&DAT_006dace0,0xff);
  frame.slot10 = &DAT_006dace0;
  FUN_00405b30(frame.slot10,0xe1,0x100,0,FUN_0045f640,FUN_0045f690);
  LoadStringA(DAT_006f7348,0x11de,&DAT_006dace0,0xff);
  frame.slot11 = &DAT_006dace0;
  FUN_00405f00(0,frame.slot11,0,0,2,99,1,0,0x4100);
  LoadStringA(DAT_006f7348,0x1af9,&DAT_006dace0,0xff);
  frame.slot12 = &DAT_006dace0;
  FUN_00405f00(0,frame.slot12,0,0x28,5,0x31,0,0,0x200);
  FUN_00405f00(0,frame.local_38,0,0x50,5,0x32,0,0,0x200);
  FUN_00405f00(0,frame.local_6c,0,0x78,5,0x33,0,0,0x200);
  if (DAT_00645d02 == 6) {
    FUN_00405f00(0,frame.local_a0,0,0xa0,5,0x34,0,0,0x200);
  }
  FUN_00406770(0);
}
