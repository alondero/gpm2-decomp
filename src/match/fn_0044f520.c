// MATCH: exact
// Oracle function at virtual address 0x0044f520. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00690a00;
extern unsigned char DAT_00692f70;
extern unsigned char DAT_00692f91;
extern int (*DAT_00695f04)();
extern unsigned int DAT_006973c0;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_00715078;
extern unsigned int DAT_00717610;
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fce0(void);
int FUN_004505d0(void);
int FUN_0046f490(int param_1);

void FUN_0044f520(void)

{
  int selected;
  
  DAT_00690a00 = DAT_00690a00 | 4;
  if (((DAT_00715078 == 0) && (DAT_00717610 == 9999)) ||
     ((DAT_00717610 != 9999 && (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)))) {
    DAT_00717610 = FUN_0044fce0();
    if (DAT_00717610 != 9999) {
      if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 4) ||
         (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 0xb)) {
        (*DAT_00695f04)();
        DAT_00717610 = 9999;
      }
      else if (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 3) {
        if (((&DAT_00692f91)[DAT_00717610 * 0x40] & 4) == 4) {
          selected = DAT_00717610;
          DAT_00717610 = 0xfffffffe;
          (*DAT_00695f04)();
          DAT_00717610 = selected;
        }
        FUN_0046f490(DAT_00717610);
      }
      else if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 9) ||
              (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 10)) {
        DAT_006973c0 = 5;
        DAT_00690a00 = DAT_00690a00 | 1;
        (*DAT_00695f04)();
        DAT_00690a00 = DAT_00690a00 & 0xfffffffe;
      }
      else {
        FUN_0044eb90(DAT_00717610,0x40);
        if ((*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 8) ||
           (*(int *)(&DAT_00692f70 + DAT_00717610 * 0x40) == 0x10)) {
          FUN_004505d0();
        }
      }
    }
    if (DAT_00717610 != 9999) {
      SetCapture(DAT_00713d40);
    }
  }
}
