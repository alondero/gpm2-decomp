// MATCH: exact
// Oracle function at virtual address 0x004bf630. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef rand
#undef sprintf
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

extern char DAT_005b4300;
extern char DAT_0069def0;
extern char DAT_0069def2;
extern char DAT_0069defc;
extern char DAT_0069defd;
extern short DAT_0069eb24;
extern unsigned char DAT_006adb1e;
extern char DAT_006b60d0;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char s_img63_pcx_007198c0[];
char * FUN_00477ad0(char *param_1,char *param_2);
bool FUN_004e77e0(int param_1,void *param_2);
int memset();
int rand();
int sprintf();
int strcpy();

void FUN_004bf630(void)

{
  struct frame {
    char *slot;
    unsigned char local_150 [16];
    char local_140 [200];
    char local_78 [20];
    undefined2 local_64;
    undefined2 local_62;
    undefined1 gap_5c [6];
    undefined2 local_5a;
    undefined1 gap_54 [4];
    undefined4 local_54;
    int local_50;
    undefined1 local_4c [72];
  } f;
  
  memset(f.local_150,0,0x10);
  strcpy(f.local_78,s_img63_pcx_007198c0);
  f.local_64 = 0x139;
  f.local_62 = 0x96;
  f.local_5a = 0x29;
  f.local_54 = 0;
  for (f.local_50 = 0; f.local_50 < 0x10; f.local_50 = f.local_50 + 1) {
    if (((rand() * 3) / 0x7fff == 0) && (f.local_150[(char)(&DAT_0069defd)[f.local_50 * 0x20]] == '\0'))
    {
      *(short *)(&DAT_0069def2 + f.local_50 * 0x20) = *(short *)(&DAT_0069def2 + f.local_50 * 0x20) + 10
      ;
      (&DAT_0069defc)[f.local_50 * 0x20] = 0;
      if ((DAT_006adb1e != '\t') || (DAT_0069eb24 != 0)) {
        FUN_00477ad0(&DAT_006b60d0 + (char)(&DAT_0069def0)[f.local_50 * 0x20] * 0x14,f.local_4c);
        LoadStringA(DAT_006f7348,0x25f7,&DAT_006dace0,0xff);
        f.slot = &DAT_006dace0;
        sprintf(f.local_140,f.slot,f.local_4c);
        FUN_004e77e0(&DAT_005b4300,f.local_140);
      }
    }
    f.local_150[(char)(&DAT_0069defd)[f.local_50 * 0x20]] = '\x01';
  }
}
