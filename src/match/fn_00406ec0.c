// MATCH: exact
// Oracle function at virtual address 0x00406ec0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int (*DAT_006be6f4)();
extern unsigned char DAT_006e5720;
extern char DAT_006e575c;
extern unsigned int DAT_00715078;
extern int DAT_00715088;
extern unsigned int DAT_0071508c;
extern int DAT_00715090;
extern unsigned int DAT_00715094;
int FUN_00406830(int param_1,byte param_2);
int FUN_004074b0(void);
int FUN_004505d0(void);
int FUN_0046f430(int param_1);

void FUN_00406ec0(void)

{
  DAT_0071508c = DAT_0071508c | 4;
  if (((DAT_00715078 == 0) && (DAT_00715090 == 9999)) ||
     (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) {
    DAT_00715090 = FUN_004074b0();
    if (DAT_00715090 != 9999) {
      _asm mov eax, dword ptr DAT_00715090
      _asm shl eax, 6
      _asm test byte ptr DAT_006e575c[eax], 1
      _asm jne epilogue
      if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 4) {
        (*DAT_006be6f4)();
        DAT_00715090 = 9999;
      }
      else if (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 3) {
        FUN_0046f430(DAT_00715090);
      }
      else if ((*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 9) ||
              (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 10)) {
        DAT_00715094 = 5;
        DAT_0071508c = DAT_0071508c | 1;
        (*DAT_006be6f4)();
        DAT_0071508c = DAT_0071508c & 0xfffffffe;
      }
      else {
        if ((*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 8) ||
           (*(int *)(&DAT_006e5720 + DAT_00715090 * 0x40) == 0x10)) {
          FUN_004505d0();
        }
        if (DAT_00715090 < DAT_00715088 + 0) {
          FUN_00406830(DAT_00715090,0x40);
        }
      }
    }
  }
epilogue:
  ;
}
