// MATCH: exact
// Oracle function at virtual address 0x004ee2b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define fgets fgets_hidden
#define fopen fopen_hidden
#define strcat strcat_hidden
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include <stdio.h>
#undef fgets
#undef fopen
#undef strcat
#undef strcmp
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

extern unsigned int DAT_005b03e8;
extern unsigned char DAT_00715008;
extern unsigned char DAT_0071b1e8;
extern unsigned char DAT_0071b1f0;
extern unsigned char DAT_0071b1f4;
extern char s__FLI_snd_0071b1f8[];
int FUN_004ee3d0(void);
int fgets();
int fopen();
int strcat();
int strcmp();
int strcpy();

undefined4 FUN_004ee2b0(char *param_1)

{
  struct frame {
    char path[200];
    char line[80];
  } f;
  
  if (((param_1 == (char *)0x0) || (*param_1 == '\0')) ||
      (strcmp(param_1,&DAT_0071b1e8) == 0)) {
    _asm cmp dword ptr [ebp + 8], 0
    _asm jne LAB_004ee2f7
LAB_004ee2f7:
    DAT_005b03e8 = 0;
    return 1;
  }
  DAT_005b03e8 = fopen(param_1,&DAT_0071b1f0);
  if (DAT_005b03e8 == 0) {
    strcpy(f.path,&DAT_00715008);
    strcat(f.path,param_1);
    DAT_005b03e8 = fopen(f.path,&DAT_0071b1f4);
    if (DAT_005b03e8 == 0) {
      return 0;
    }
  }
  fgets(f.line,0x4e,DAT_005b03e8);
  if (strcmp(f.line,s__FLI_snd_0071b1f8) != 0) {
    return 0;
  }
  FUN_004ee3d0();
  return 1;
}
