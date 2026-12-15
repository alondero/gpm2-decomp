// MATCH: exact
// Oracle function at virtual address 0x0051e1a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0054e130;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern unsigned char DAT_0066dc37;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715088;
extern char DAT_0071c2d8;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406770(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00450010(int param_1);
int FUN_00487760(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_0051e690(void);
int FUN_0051e7c0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0051e1a0(void)

{
  struct {
    int temp9;
    char *fmt10;
    int temp8;
    char *fmt9;
    int temp7;
    char *fmt8;
    int temp6;
    char *fmt7;
    int temp5;
    char *fmt6;
    int temp4;
    char *fmt5;
    int temp3;
    char *fmt4;
    int temp2;
    char *fmt3;
    int temp1;
    char *fmt2;
    char *fmt1;
    char *fmt0;
    char *error_text;
    char *error_title;
    int id;
  } frame;
  
  frame.id = 0x2135;
  if ((8 <= *(byte *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8)) ||
      ((DAT_0066dc37 == 5) && (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82))) {
    LoadStringA(DAT_006f7348,0x2404,&DAT_006e8a00,0xff);
    frame.error_title = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x3b70,&DAT_006dace0,0xff);
    frame.error_text = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,frame.error_text,frame.error_title,0);
  }
  else {
    DAT_0054e130 = (uint)*(byte *)(DAT_00645d00 * 0x606 + 0x16 + DAT_00638ba8);
    FUN_00487760();
    FUN_005232f0();
    FUN_00527040();
    LoadStringA(DAT_006f7348,0x2340,&DAT_006dace0,0xff);
    frame.fmt0 = &DAT_006dace0;
    FUN_00405b30(frame.fmt0,0x1e0,0x140,0,FUN_0051e690,FUN_0051e7c0);
    FUN_00405c90(1);
    FUN_00405f00(0,&DAT_0071c2d8,0x1a8,0xf6,1,0x70,0,
                 ((((uint)*(short *)(DAT_00645d00 * 0x606 + 0x74 + DAT_00638ba8)) & 0x200) < 1 ? 2 : 0) + 0xb,
                 0x8000);
    LoadStringA(DAT_006f7348,0x2342,&DAT_006dace0,0xff);
    frame.fmt1 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt1,0,0xae,6,99,1,0,0x800);
    frame.temp1 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp1,&DAT_006dace0,0xff);
    frame.fmt2 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt2,0,0x3c,6,0x62,1,0,0x400);
    frame.temp2 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp2,&DAT_006dace0,0xff);
    frame.fmt3 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt3,0,0x62,6,0x61,1,0,0x400);
    frame.temp3 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp3,&DAT_006dace0,0xff);
    frame.fmt4 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt4,0,0x88,6,0x74,7,0,0x400);
    frame.temp4 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp4,&DAT_006dace0,0xff);
    frame.fmt5 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt5,0,0xae,6,0x64,1,0,0x400);
    frame.temp5 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp5,&DAT_006dace0,0xff);
    frame.fmt6 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt6,0,0xd4,6,0x65,1,0,0x400);
    frame.temp6 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp6,&DAT_006dace0,0xff);
    frame.fmt7 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt7,0,0x3c,6,0x6d,1,0,0x800);
    frame.temp7 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp7,&DAT_006dace0,0xff);
    frame.fmt8 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt8,0,0x62,6,0x71,7,0,0x800);
    frame.temp8 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp8,&DAT_006dace0,0xff);
    frame.fmt9 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt9,0,0x88,6,0x6e,6,0,0x800);
    frame.temp9 = frame.id;
    frame.id++;
    LoadStringA(DAT_006f7348,frame.temp9,&DAT_006dace0,0xff);
    frame.fmt10 = &DAT_006dace0;
    FUN_00405f00(3,frame.fmt10,0,0xd4,6,0x74,1,0,0x800);
    if ((DAT_0066dc37 != 5) || (DAT_00645d02 == 5)) {
      FUN_00450010(DAT_00715088 + -1);
    }
    FUN_00406770(0);
    FUN_004f7d80(0,DAT_006e932c);
  }
}
