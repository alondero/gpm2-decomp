// MATCH: exact
// Oracle function at virtual address 0x004b3460. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#include <windows.h>
#undef strcmp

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

extern int DAT_005cb0dc;
extern char DAT_005f3190;
extern char DAT_005f31bc;
extern int DAT_0061b24c;
extern char DAT_007191f0;
extern char s_GPM2MICP_INI_007193f0[];
extern char s_GPM_INSTALL_00719410[];
extern char s_LEVEL_00719408[];
extern char s_MINIMAL_00719400[];
extern char s_MINIMAL_0071941c[];
extern char s_mix_wav_007193e8[];
int strcmp();

char FUN_004b3460(void)

{
  struct {
    int handle;
    int filename;
    char profile[50];
  } f;

  f.filename = (int)s_mix_wav_007193e8;
  f.handle = _lopen(f.filename,0);
  if (f.handle == -1) {
    return 0;
  }
  _hread(f.handle,&DAT_005f3190,0x38);
  DAT_005cb0dc = (int)&DAT_005f3190;
  DAT_0061b24c = *(int *)(DAT_005cb0dc + 0x2c);
  _hread(f.handle,&DAT_005f3190,DAT_0061b24c);
  _lclose(f.handle);
  GetPrivateProfileStringA
            (s_GPM_INSTALL_00719410,s_LEVEL_00719408,s_MINIMAL_00719400,f.profile,0x32,
             s_GPM2MICP_INI_007193f0);
  DAT_007191f0 = 1;
  if (strcmp(f.profile,s_MINIMAL_0071941c) == 0) {
    DAT_007191f0 = 0;
  }
  return 1;
}
