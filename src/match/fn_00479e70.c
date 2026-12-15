// MATCH: exact
// Oracle function at virtual address 0x00479e70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069ed20;
extern int DAT_0067dc3c;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00450ad0(void);
int FUN_0047b280(void);
int FUN_0047e8e0(void);
int FUN_004d77a0(void);

void FUN_00479e70(void)

{
  struct {
    int ss;
    int ff;
    int local_c;
    int local_8;
  } frame;
  
  if (DAT_0069c998 == 0) {
    switch(DAT_00717610) {
    case 0:
      FUN_004d77a0();
      FUN_00409dc0(0);
      break;
    case 1:
      FUN_004d77a0();
      if (DAT_0067dc3c == 1) {
        FUN_0047e8e0();
      }
      else {
        FUN_0040b0a0();
      }
      break;
    default:
      if (DAT_006e8ef0 == '\n') {
        frame.local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        frame.local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      if (frame.local_8 >= 100) {
        FUN_004d77a0();
        FUN_00450ad0();
        break;
      }
      {
        if (DAT_006e8ef0 == '\n') {
          frame.local_c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
          frame.local_c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        DAT_0069c99c = frame.local_c + -0x14;
        if (*(byte *)(&DAT_0069ed20 + DAT_006dc7e0 * 0xe78 + DAT_0069c99c) != 0xff) {
          LoadStringA(DAT_006f7348,0x187b,&DAT_006e8a00,0xff);
          frame.ff = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x187a,&DAT_006dace0,0xff);
          frame.ss = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,frame.ss,frame.ff,0);
        }
        else {
          FUN_0047b280();
        }
      }
      break;
    }
  }
}
