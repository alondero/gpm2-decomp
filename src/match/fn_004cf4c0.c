// MATCH: exact
// Oracle function at virtual address 0x004cf4c0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_td_pman2_pcx_007199c0[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411d80(char *param_1,undefined4 param_2);
int sprintf();

void FUN_004cf4c0(void)

{
  struct {
    char *third_row;
    char *second_row;
    char *first_row;
    char *else_format;
    char *else_text;
    char *if_format;
    char *if_text;
    int y;
    int x;
    char text[272];
  } frame;
  
  frame.x = 0x140;
  frame.y = 0x5f;
  FUN_00411d80(s_td_pman2_pcx_007199c0,0x34);
  DAT_006dd4f8 = 0xb;
  FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[DAT_006dc7e0 * 0xe78]],frame.x,
               frame.y,0);
  frame.y = frame.y + 0x14;
  if ((byte)(&DAT_005ca180)[(uint)DAT_005ca094 * 0x2c] == 0x11) {
    LoadStringA(DAT_006f7348,*(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) + 0x131,
                &DAT_006e8a00,0xff);
    frame.if_text = (char *)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1b6d,&DAT_006dace0,0xff);
    frame.if_format = (char *)&DAT_006dace0;
    sprintf(frame.text,frame.if_format,frame.if_text);
  }
  else {
    LoadStringA(DAT_006f7348,(byte)(&DAT_005ca180)[(uint)DAT_005ca094 * 0x2c] + 0x11f,&DAT_006e8a00,
                0xff);
    frame.else_text = (char *)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1b6d,&DAT_006dace0,0xff);
    frame.else_format = (char *)&DAT_006dace0;
    sprintf(frame.text,frame.else_format,frame.else_text);
  }
  FUN_004039a0(frame.text,frame.x,frame.y,0);
  frame.y = frame.y + 0x10;
  LoadStringA(DAT_006f7348,0x8ad,&DAT_006dace0,0xff);
  frame.first_row = (char *)&DAT_006dace0;
  FUN_004039a0(frame.first_row,frame.x,frame.y,0);
  frame.y = frame.y + 0x10;
  LoadStringA(DAT_006f7348,0x8ae,&DAT_006dace0,0xff);
  frame.second_row = (char *)&DAT_006dace0;
  FUN_004039a0(frame.second_row,frame.x,frame.y,0);
  frame.y = frame.y + 0x10;
  LoadStringA(DAT_006f7348,0x8af,&DAT_006dace0,0xff);
  frame.third_row = (char *)&DAT_006dace0;
  FUN_004039a0(frame.third_row,frame.x,frame.y,0);
}
