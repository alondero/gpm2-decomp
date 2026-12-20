// MATCH: exact
// Oracle function at virtual address 0x00474040. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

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

extern int DAT_0069c994;
extern char DAT_0069f500;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern char DAT_00717dc0;
extern char DAT_00717dc4;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(int param_1);
int FUN_0046f4f0(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int FUN_004742b0(void);
int FUN_00474390(void);
int FUN_00475610(void);
int sprintf();

void FUN_00474040(int param_1)

{
  struct {
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
  } s;
  char local_54 [80];
  
  DAT_0069c994 = param_1;
  if (param_1 == 1) {
    LoadStringA(DAT_006f7348,0x2430,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    FUN_00405b30(s.slot0,0x118,0xb4,2,(void *)FUN_004742b0,(void *)FUN_00474390);
  }
  else {
    LoadStringA(DAT_006f7348,0x2430,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    FUN_00405b30(s.slot1,0x118,0xaa,2,(void *)FUN_004742b0,(void *)FUN_00474390);
  }
  DAT_006be744 = 0x82;
  DAT_006e8eec = DAT_006be744;
  if (param_1 == 1) {
    LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
    s.slot2 = &DAT_006dace0;
    FUN_00405f00(0,s.slot2,0,0,2,0x6f,1,0,0x4100);
    LoadStringA(DAT_006f7348,0x225e,&DAT_006dace0,0xff);
    s.slot3 = &DAT_006dace0;
    FUN_00405f00(0,s.slot3,0,0,3,0x61,1,0,0x5000);
  }
  else {
    LoadStringA(DAT_006f7348,0x12f0,&DAT_006dace0,0xff);
    s.slot4 = &DAT_006dace0;
    FUN_00405f00(0,s.slot4,0,0,2,0x6f,1,0,0x4100);
    LoadStringA(DAT_006f7348,0x225f,&DAT_006dace0,0xff);
    s.slot5 = &DAT_006dace0;
    FUN_00405f00(0,s.slot5,0,0,3,0x6d,1,0,0x5000);
  }
  if (param_1 == 1) {
    sprintf(local_54,&DAT_00717dc0,FUN_00475610());
    FUN_0046f4f0(0x55,0x46,0xaa,0x58,0,8,local_54,0);
  }
  else {
    sprintf(local_54,&DAT_00717dc4,*(undefined4 *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78));
    FUN_0046f4f0(0x55,0x46,0xaa,0x58,0,8,local_54,0);
  }
  FUN_00406770(0);
}
