// MATCH: exact
// Oracle function at virtual address 0x00460e50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb5a;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined1 param_5);
int FUN_0044ad40(int param_1,int param_2,uint param_3);

void FUN_00460e50(void)

{
  struct {
    int jj;
    int mm;
    int local_14;
    int local_10;
    UINT local_c;
    undefined4 local_8;
  } f;
  
  f.local_10 = 0;
  f.local_14 = 0x32;
  f.local_c = 0x1cca;
  FUN_0044ad40(2,DAT_00715088 + -1,1);
  LoadStringA(DAT_006f7348,0x1cd6,&DAT_006dace0,0xff);
  f.mm = (int)&DAT_006dace0;
  FUN_00406de0(f.mm,0x14,0x1e,0,0xdc);
  for (; f.local_10 < 6; f.local_10 = f.local_10 + 1) {
    if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_10] == '\0') {
      if (f.local_10 == DAT_0069c994) {
        f.local_8 = 0xdc;
      }
      else {
        f.local_8 = 0xb;
      }
      LoadStringA(DAT_006f7348,f.local_c,&DAT_006dace0,0xff);
      f.jj = (int)&DAT_006dace0;
      FUN_00406de0(f.jj,0x14,f.local_14,0,f.local_8);
      f.local_14 = f.local_14 + 0x12;
    }
    f.local_c = f.local_c + 1;
  }
  if (f.local_14 == 0x32) {
    DAT_0069c998 = 1;
  }
}
