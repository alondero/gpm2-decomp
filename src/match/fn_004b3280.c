// MATCH: exact
// Oracle function at virtual address 0x004b3280. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005cafd4;
extern int DAT_005cb0dc;
extern char DAT_005cb0e0;
extern char DAT_005cb108;
extern char DAT_005cb10c;
extern int DAT_005f3180;
extern int DAT_0061b234;
extern int DAT_0061b24c;

char FUN_004b3280(undefined4 param_1,LPCSTR param_2)

{
  HFILE hFile;
  
  if ((0x27100 < DAT_0061b234) || (DAT_0061b234 < 1)) {
    return 0;
  }
  hFile = _lopen(param_2,0);
  if (hFile == -1) {
    return 0;
  }
  _hread(hFile,&DAT_005cb0e0 + DAT_0061b234,0x38);
  DAT_005f3180 = &DAT_005cb0e0 + DAT_0061b234;
  DAT_0061b24c = *(int *)(DAT_005f3180 + 0x2c);
  if ((160000 < DAT_0061b24c) || (DAT_0061b24c < 1)) {
    DAT_0061b24c = *(int *)(DAT_005f3180 + 0x28);
  }
  if ((0x27100 < DAT_0061b24c) || (DAT_0061b24c < 1)) {
    _lclose(hFile);
    return 0;
  }
  if (DAT_005cafd4 == '\0') {
    *(int *)(DAT_005cb0dc + 4) = *(int *)(DAT_005cb0dc + 4) + DAT_0061b24c;
    *(int *)(DAT_005cb0dc + 0x2c) = *(int *)(DAT_005cb0dc + 0x2c) + DAT_0061b24c;
    *(int *)(DAT_005cb0dc + 0x34) = *(int *)(DAT_005cb0dc + 0x34) + DAT_0061b24c;
  }
  else {
    *(int *)(DAT_005cb0dc + 0x28) = *(int *)(DAT_005cb0dc + 0x28) + DAT_0061b24c;
  }
  _hread(hFile,&DAT_005cb0e0 + DAT_0061b234,DAT_0061b24c);
  _lclose(hFile);
  DAT_0061b234 = DAT_0061b234 + DAT_0061b24c;
  return 1;
}
