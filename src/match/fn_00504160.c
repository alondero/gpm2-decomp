// MATCH: exact
// Oracle function at virtual address 0x00504160. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006515b0;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006dd3f0;
extern char s__s_DataFile_tmp_0071b918[];
int FUN_004415c0(undefined4 param_1,undefined4 param_2);
int FUN_005068a0(undefined4 param_1,LPCSTR param_2,undefined1 param_3);
int sprintf();

void FUN_00504160(undefined4 param_1,int param_2,undefined4 param_3)

{
  struct {
    CHAR output[24];
    int outer;
    int result;
    HFILE file;
    CHAR *cursor;
    char path[100];
    int inner;
  } f;
  
  sprintf(f.path,s__s_DataFile_tmp_0071b918,&DAT_006dd3f0);
  f.file = _lcreat(f.path,0);
  _lwrite(f.file,(LPCCH)&param_2,4);
  _lwrite(f.file,&DAT_0069eb30 + param_2 * 0xe78,0xe78);
  _lwrite(f.file,&DAT_006515b0 + param_2 * 0x62,0x62);
  _lwrite(f.file,&DAT_006b4780 + param_2 * 0x1b0,0x90);
  _lwrite(f.file,&DAT_006b4780 + param_2 * 0x1b0 + 0x90,0x90);
  _lwrite(f.file,&DAT_006b4780 + param_2 * 0x1b0 + 0x120,0x90);
  f.cursor = f.output;
  for (f.outer = 0; f.outer < 4; f.outer = f.outer + 1) {
    f.result = FUN_004415c0(f.outer + 4,param_2);
    *f.cursor = (CHAR)f.result;
    f.cursor = f.cursor + 1;
    switch(f.outer) {
    case 0:
      for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
        *f.cursor = (&DAT_006b3d4c)[f.result * 0x13 * 4 + f.inner * 2];
        f.cursor = f.cursor + 1;
      }
      break;
    case 1:
      for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
        *f.cursor = (&DAT_006ac4fc)[f.result * 0x13 * 4 + f.inner * 2];
        f.cursor = f.cursor + 1;
      }
      break;
    case 2:
      for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
        *f.cursor = (&DAT_006ad16c)[f.result * 0x13 * 4 + f.inner * 2];
        f.cursor = f.cursor + 1;
      }
      break;
    case 3:
      for (f.inner = 0; f.inner < 5; f.inner = f.inner + 1) {
        *f.cursor = (&DAT_0069d25e)[f.inner * 2 + f.result * 0x4e];
        f.cursor = f.cursor + 1;
      }
    default:
      break;
    }
  }
  _lwrite(f.file,f.output,0x18);
  _lclose(f.file);
  FUN_005068a0(param_1,f.path,param_3);
}
