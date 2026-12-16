// MATCH: exact
// Oracle function at virtual address 0x00411340. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memmove
#undef strchr
#undef strcpy
#undef strlen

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

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f734c;
extern unsigned char DAT_00713d00;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411410(int param_1,int param_2);
int FUN_0044c800(char *param_1);
int memmove();
int strchr();
int strcpy();
int strlen();

int FUN_00411340(int param_1)

{
  struct frame {
    int result;
    char *colon;
    char text[100];
  } f;
  
  FUN_00411410(DAT_006e8eec + 7,DAT_006f734c + -0xe,0);
  if (param_1 != 0) {
    f.result = FUN_0044c800(&DAT_00713d00);
  }
  else {
    DAT_006dd4f8 = 0xb;
    strcpy(f.text,&DAT_00713d00);
    f.colon = strchr(f.text,0x3a);
    if (f.colon != (char *)0x0) {
      memmove(f.colon,f.colon + 1,strlen(f.colon));
    }
    DAT_006dd4f8 = 0xb;
    f.result = FUN_004039a0(f.text,DAT_006e8eec + 0xe,DAT_006be744 + 2,4) + 2;
  }
  return f.result;
}
