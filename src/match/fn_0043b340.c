// MATCH: exact
// Oracle function at virtual address 0x0043b340. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define fclose fclose_hidden
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fclose
#undef fgets
#undef fopen
#undef strchr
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

extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3940;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_00716830;
extern char s_persname_dat_00716834[];
char * FUN_00477ad0(char *param_1,char *param_2);
int fclose();
int fgets();
int fopen();
int strchr();
int strcpy();

void FUN_0043b340(void)

{
  struct {
    int counter;
    char *newline;
    FILE *file;
    char text[80];
  } f;

  f.counter = 0;
  f.file = fopen(s_persname_dat_00716834,&DAT_00716830);
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0xe)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_0069e0f0 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x4e)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006b1620 + f.counter++ * 0x15,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x20)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006b10e0 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x20)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006aceb0 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x20)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_0069dc50 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x20)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006b30e0 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x10)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_0069e890 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x10)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006b60d0 + f.counter++ * 0x14,f.text);
    }
  }
  f.counter = 0;
  while ((fgets(f.text,0x50,f.file) != 0) && (f.counter < 0x32)) {
    if (f.text[0] != '/') {
      f.newline = strchr(f.text,10);
      if (f.newline != (char *)0x0) {
        *f.newline = '\0';
      }
      FUN_00477ad0(f.text,f.text);
      strcpy(&DAT_006b3940 + f.counter++ * 0x14,f.text);
    }
  }
  fclose(f.file);
}
