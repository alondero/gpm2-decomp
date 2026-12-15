// MATCH: exact
// Oracle function at virtual address 0x004d85a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005beb90;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004d88d0(int param_1);
int FUN_004d8ab0(int param_1);
int FUN_004d91a0(int param_1);
int FUN_004da0b0(int param_1);
int FUN_004da3c0(int param_1);
int FUN_004daca0(int param_1);
int FUN_004db4b0(int param_1);
int FUN_004db9d0(int param_1);
int FUN_004dbcf0(int param_1);
int FUN_004dc120(int param_1);
int FUN_004dc5f0(int param_1);
int FUN_004dcd80(int param_1);
int FUN_004dd340(int param_1);
int sprintf();

void FUN_004d85a0(int param_1,int param_2)

{
  struct {
    char *name_format;
    char *number_format;
    char *negative_format;
    int unused_y;
    int action;
    char text[200];
  } frame;
  
  frame.action = (int)*(short *)(&DAT_005beb90 + param_2 * 0x2a + param_1 * 0xb7c);
  frame.unused_y = 0x91;
  FUN_0049d850(0x58,0x32,0x1d4,0x152);
  DAT_006dd4f8 = 0xb;
  if (frame.action < 0) {
    frame.action = -frame.action;
    LoadStringA(DAT_006f7348,0x9fa,&DAT_006dace0,0xff);
    frame.negative_format = (char *)&DAT_006dace0;
    FUN_004039a0(frame.negative_format,0x186,0x147,0);
  }
  LoadStringA(DAT_006f7348,0x9fb,&DAT_006dace0,0xff);
  frame.number_format = (char *)&DAT_006dace0;
  sprintf(frame.text,frame.number_format,((int)DAT_0069c998 >> 8) + 1,DAT_0069c998 & 0xff);
  FUN_004039a0(frame.text,0x1a4,0x37,0);
  FUN_004039a0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14,0x78,0x37,0);
  LoadStringA(DAT_006f7348,0x9fc,&DAT_006dace0,0xff);
  frame.name_format = (char *)&DAT_006dace0;
  sprintf(frame.text,frame.name_format,
          (&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]]);
  FUN_004039a0(frame.text,0x78,0x4b,0);
  switch(frame.action) {
  case 0:
    FUN_004d88d0(param_1);
    break;
  case 1:
    FUN_004d91a0(param_1);
    break;
  case 3:
    FUN_004da0b0(param_1);
    break;
  case 4:
    FUN_004dbcf0(param_1);
    break;
  case 5:
    FUN_004dc5f0(param_1);
    break;
  case 6:
    FUN_004dc120(param_1);
    break;
  case 9:
    FUN_004daca0(param_1);
    break;
  case 10:
    FUN_004da3c0(param_1);
    break;
  case 7:
    FUN_004d8ab0(param_1);
    break;
  case 0xb:
    FUN_004db9d0(param_1);
    break;
  case 0xc:
    FUN_004db4b0(param_1);
    break;
  case 8:
    FUN_004dcd80(param_1);
    break;
  case 0xe:
    FUN_004dd340(param_1);
    break;
  case 2:
  case 0xd:
    break;
  }
}
