// MATCH: exact
// Oracle function at virtual address 0x004cccf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern int DAT_006e932c;
extern char s_ERROR_0071993c[];
extern char s_drivers__d_and__d_point_to_the_s_0071990c[];
int sprintf();

void FUN_004cccf0(void)

{
  char local_d4 [200];
  int local_c;
  int local_8;
  
  for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
    for (local_c = 0; local_c < 0x4e; local_c = local_c + 1) {
      if ((((&DAT_006adb21)[0 + local_c * 0xae] == (&DAT_006adb21)[local_8 * 0xae]) &&
          ((&DAT_006adb22)[0 + local_c * 0xae] == (&DAT_006adb22)[local_8 * 0xae])) &&
         ((local_c + 0) != local_8)) {
        sprintf(local_d4,s_drivers__d_and__d_point_to_the_s_0071990c,local_c,local_8);
        MessageBoxA(DAT_006e932c,local_d4,s_ERROR_0071993c,0);
      }
    }
  }
}
