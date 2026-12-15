// MATCH: exact
// Oracle function at virtual address 0x00513690. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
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
#define CONCAT13(a, b) (((unsigned int)(unsigned char)(a) << 24) | ((unsigned int)(b) & 0xffframe.ff.ff))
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

extern unsigned int DAT_0054dfc0;
extern unsigned int DAT_0057b2ee;
extern unsigned short DAT_0061b262;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006b47ae;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern int DAT_0071760c;
extern unsigned char DAT_0071be80;
extern unsigned int DAT_0071be90;
extern unsigned char DAT_0071bf2c;
extern unsigned char DAT_0071bf30;
extern unsigned char DAT_0071bf34;
extern unsigned char DAT_0071bf38;
extern unsigned char DAT_0071bf3c;
extern unsigned char DAT_0071bf40;
extern unsigned char DAT_0071bf44;
extern unsigned char DAT_0071bf48;
extern unsigned char DAT_0071bf4c;
extern unsigned char DAT_0071bf50;
extern unsigned char DAT_0071bf54;
extern unsigned char DAT_0071bf58;
extern unsigned char DAT_0071bf5c;
extern unsigned char DAT_0071bf60;
extern unsigned char DAT_0071bf64;
extern unsigned char DAT_0071bf68;
extern char s_dumgame_pcx_0071bf10[];
extern char s_pitbutts_edy_0071bf1c[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_0040d760(void);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int FUN_004f50e0(int param_1);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_004f8bf0(void);
int FUN_0050ac70(void);
int FUN_005134f0(int param_1,int param_2);
int FUN_00513da0(void);
int FUN_00514450(void);
int FUN_00514fd0(void);
int FUN_00523130(void);
int memcpy();
int sprintf();
int strcpy();

void FUN_00513690(void)

{
  struct {
    int ff;
    unsigned int loop;
    int saved;
    int x;
    int y;
    int threshold;
    char text[60];
    int dead;
  } frame;
  
  frame.loop = 0;
  frame.dead = 0;
  frame.threshold = 100;
  frame.saved = DAT_0054dfc0;
  if (DAT_0057b2ee != 0) {
    FUN_00523130();
  }
  FUN_0050ac70();
  FUN_004f8bf0();
  FUN_004f50e0(0);
  DAT_0061b262 = 3;
  FUN_00411d80(s_dumgame_pcx_0071bf10,0x104);
  FUN_0040d760();
  DAT_006dc704 = DAT_006f7344;
  FUN_00403340(s_pitbutts_edy_0071bf1c,DAT_006dc704,0xb9a0);
  memcpy((void *)(DAT_00713cf0 + 0x7bc0),(void *)(DAT_0069c99c * 0x606 + DAT_00638ba8),0x606);
  DAT_0071be90 = 0xffffffff;
  if ((frame.saved != 0) && ((DAT_0066e508 & 0x200) != 0)) {
    for (; frame.loop < 4; frame.loop = frame.loop + 1) {
      if ((*(short *)(&DAT_006b47ae +
                     DAT_0069c998 * 0x90 +
                     DAT_0069c994 * 0x1b0 + (uint)(byte)(&DAT_0071be80)[frame.loop] * 2) < 0x19) &&
         (*(short *)(&DAT_006b47ae +
                    DAT_0069c998 * 0x90 +
                    DAT_0069c994 * 0x1b0 + (uint)(byte)(&DAT_0071be80)[frame.loop] * 2) < frame.threshold)) {
        DAT_0071be90 = frame.loop;
        frame.threshold = *(short *)(&DAT_006b47ae +
                          DAT_0069c998 * 0x90 +
                          DAT_0069c994 * 0x1b0 + (uint)(byte)(&DAT_0071be80)[DAT_0071be90] * 2);
      }
    }
  }
  FUN_0044e0e0(FUN_00513da0,FUN_00514fd0,FUN_00514450);
  FUN_0044e240(0,&DAT_0071bf2c,0x23a,0x199,2,0x400d,1,1,0);
  LoadStringA(DAT_006f7348,0x1c93,&DAT_006dace0,0xff);
  frame.ff = (int)&DAT_006dace0;
  FUN_0044e240(0,frame.ff,0x113,0x6b,2,100,1,0,0);
  if (FUN_005134f0(DAT_0069c994,DAT_0069c998) == 0) {
    FUN_00450010(DAT_0071760c + -1);
  }
  if (*(char *)(DAT_0069c99c * 0x606 + 0x7e + DAT_00638ba8) < '\0') {
    strcpy(frame.text,&DAT_0071bf30);
  }
  else {
    sprintf(frame.text,&DAT_0071bf34,(int)*(char *)(DAT_0069c99c * 0x606 + 0x7e + DAT_00638ba8));
  }
  FUN_0046f600(0x65,0x5f,0x8d,0x73,0,2,frame.text,0);
  FUN_0044e240(0,&DAT_0071bf38,0xa2,0x5f,2,0,0,0,8);
  FUN_0044e240(0,&DAT_0071bf3c,0x8e,0x5f,2,0,0,0,0x10);
  for (frame.loop = 0; (int)frame.loop < 8; frame.loop = frame.loop + 1) {
    FUN_0044e240(0,&DAT_0071bf40,0x84,frame.loop * 0x16 + 0xde,2,0,0,0,0x20);
  }
  frame.x = 0x38;
  frame.y = 0xab;
  for (frame.loop = 0; (int)frame.loop < 4; frame.loop = frame.loop + 1) {
    FUN_0044e240(0,&DAT_0071bf44,frame.x,frame.y,1,0,0,
                 0xd - (((*(byte *)(frame.loop * 1 + DAT_0069c99c * 0x606 + 0x5e + DAT_00638ba8) ==
                               0xff) ? -1 : 0) & 2),0x8000);
    sprintf(frame.text,&DAT_0071bf48,
            (uint)*(byte *)(frame.loop * 1 + DAT_0069c99c * 0x606 + 0x5e + DAT_00638ba8));
    FUN_0046f600(frame.x + 0x15,frame.y,frame.x + 0x3d,frame.y + 0x12,0,2,frame.text,0);
    if (*(byte *)(frame.loop * 1 + DAT_0069c99c * 0x606 + 0x5e + DAT_00638ba8) == 0xff) {
      FUN_00450010(DAT_0071760c + -1);
    }
    frame.x = frame.x + 0x4a;
  }
  FUN_0044e240(0,&DAT_0071bf4c,500,0x199,2,0x401b,1,3,0);
  FUN_0044e240(0xc,&DAT_0071bf50,0x1ae,0x199,2,0x20,1,5,0);
  if ((DAT_0066dc37 == '\x05') && ((DAT_0066e508 & 0x200) != 0)) {
    if (DAT_0071be90 == 0xffffffff) {
      FUN_0044fe20(DAT_0071760c + -1,0);
    }
  }
  else {
    FUN_00450010(DAT_0071760c + -1);
    FUN_00450010(DAT_0071760c + -2);
  }
  FUN_0044e240(0,&DAT_0071bf54,0x23a,0xd1,0,0,0,7,0);
  FUN_0044e240(0,&DAT_0071bf58,0x23a,0x103,0,0,0,9,0);
  FUN_0044e240(0,&DAT_0071bf5c,0x23a,0x135,0,0,0,0xb,0);
  FUN_0044e240(0,&DAT_0071bf60,0x23a,0x167,0,0,0,0x11,0);
  if ((DAT_0066dc37 == '\x05') && (DAT_0067db2b == '\x01')) {
    FUN_00450010(DAT_0071760c + -1);
    FUN_00450010(DAT_0071760c + -2);
    FUN_00450010(DAT_0071760c + -3);
    FUN_00450010(DAT_0071760c + -4);
    FUN_0044e240(0,&DAT_0071bf64,0x23a,0x167,0,0,0,0xd,0);
  }
  else {
    FUN_0044e240(0,&DAT_0071bf68,0x23a,0x9f,0,0,0,0xd,0);
  }
  if (*(byte *)(DAT_0069c99c * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
    for (frame.loop = 2; (int)frame.loop < DAT_0071760c; frame.loop = frame.loop + 1) {
      FUN_00450010(frame.loop);
    }
  }
  FUN_0044ead0(0);
  FUN_004f7d80(0,DAT_006e932c);
}
