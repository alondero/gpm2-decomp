// MATCH: exact
// Oracle function at virtual address 0x0052f410. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638bb0;
extern char DAT_00638cb4;
extern char DAT_00638cb6;
extern char DAT_00638cb8;
extern char DAT_00638cba;
extern char DAT_00638cbc;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
undefined * FUN_004087b0(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d6d0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00477ad0(int param_1,int param_2);
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_00484bc0(int param_1);
int FUN_004875c0(void);
int FUN_00489aa0(undefined4 param_1,int param_2);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004a1850(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
undefined4 FUN_0052fb30(int param_1,UINT param_2);
int FUN_00531b40(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00532960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int sprintf();
int strcpy();

void FUN_0052f410(void)

{
  struct {
    int ss;
    int cc;
    int ff;
    int vv;
    int ii;
    int cccc;
    int sprite;
    char name[52];
    char message[52];
    char text[200];
    undefined1 first;
    undefined1 second;
  } frame;
  
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    frame.first = (undefined1)DAT_0067db2c;
    frame.second = (undefined1)DAT_00638cf0;
    FUN_00506c40(0x39,0,0xfc,0,&frame.first,2);  }
  else {
    if (DAT_0066dc37 != 5) {
      if ((DAT_0066dc37 == 2) && (FUN_0052fb30((int)DAT_00645d00,0x3b6e) == 0)) {
        return;
      }
      if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x87) ||
         ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82 ||
          (*(byte *)(DAT_00645d00 * 0x606 + 0x20 + DAT_00638ba8) <=
           *(byte *)(DAT_00645d00 * 0x606 + 0x22 - 1 + DAT_00638ba8))))) {
        if ((DAT_0066dc37 == '\x01') || ((DAT_0066e508 & 8) != 0)) {
          LoadStringA(DAT_006f7348,0x240f,&DAT_006dace0,0xff);
          frame.cccc = (int)&DAT_006dace0;
          strcpy(frame.message,frame.cccc);
        }
        else if (DAT_0066dc37 == '\x02') {
          LoadStringA(DAT_006f7348,0x240e,&DAT_006dace0,0xff);
          frame.ii = (int)&DAT_006dace0;
          strcpy(frame.message,frame.ii);
        }
        else {
          LoadStringA(DAT_006f7348,0x2410,&DAT_006dace0,0xff);
          frame.vv = (int)&DAT_006dace0;
          strcpy(frame.message,frame.vv);
        }
        FUN_00477ad0((int)FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8)),(int)frame.name);
        LoadStringA(DAT_006f7348,0x1bf5,&DAT_006dace0,0xff);
        frame.ff = (int)&DAT_006dace0;
        sprintf(frame.text,frame.ff,frame.name,frame.message);
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0) &&
           (*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8) != DAT_0057b2e6)) {
          LoadStringA(DAT_006f7348,0x1bf6,&DAT_006e8a00,0xff);
          frame.cc = (int)&DAT_006e8a00;
          FUN_00531b40((int)*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8),DAT_006e932c,
                       frame.text,frame.cc,0);
        }
        else {
          LoadStringA(DAT_006f7348,0x1bf6,&DAT_006e8a00,0xff);
          frame.ss = (int)&DAT_006e8a00;
          FUN_0044d6d0(DAT_006e932c,frame.text,frame.ss,0);
        }
      }
      else if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x8d) &&
              (*(byte *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
        frame.sprite = 0x82;
        FUN_0049d850((int)*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8),
                     (int)*(short *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8),0xc,0xc);
        if ((*(byte *)(DAT_00645d00 * 0x606 + 0x21 + DAT_00638ba8) == '\0') &&
           (*(byte *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
          *(undefined2 *)(DAT_00645d00 * 0x606 + 4 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
          frame.sprite = frame.sprite + 1;
          *(undefined2 *)(DAT_00645d00 * 0x606 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
          frame.sprite = frame.sprite + 1;
          *(undefined2 *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
          frame.sprite = frame.sprite + 1;
          *(short *)(DAT_00645d00 * 0x606 + 10 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite] * 2;
          frame.sprite = frame.sprite + 1;
          *(undefined2 *)(DAT_00645d00 * 0x606 + 0x66 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
          frame.sprite = frame.sprite + 1;
          *(undefined2 *)(DAT_00645d00 * 0x606 + 0x62 + DAT_00638ba8) =
               *(undefined2 *)(DAT_00645d00 * 0x606 + 0x66 + DAT_00638ba8);
          *(undefined2 *)(DAT_00645d00 * 0x606 + 100 + DAT_00638ba8) = 0;
          *(undefined2 *)(DAT_00645d00 * 0x606 + 0x512 + DAT_00638ba8) = 0;
          FUN_0044d6a0((int)*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8),
                       (int)*(short *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8),0xc,0xc);
        }
        *(undefined2 *)(DAT_00645d00 * 0x606 + 0x1a + DAT_00638ba8) = 0;
        DAT_0066e508 = DAT_0066e508 & 0xff7f;
        FUN_004a1850();
        FUN_00489aa0((int)DAT_0067db2c,(int)DAT_00638cf0);
        if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
          FUN_00532960(0,0,0x74,(int)DAT_00645d00,0);
        }
        FUN_00484bc0((int)DAT_00645d00);
        FUN_00482840(0x80,1);
        FUN_004f7d80(0,DAT_006e932c);
        FUN_004875c0();
      }
    }
  }
}
