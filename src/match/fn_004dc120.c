// MATCH: exact
// Oracle function at virtual address 0x004dc120. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned char DAT_005beb9a;
extern unsigned char DAT_005beb9e;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071a898;
extern unsigned char DAT_0071a89c;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
int FUN_00441770(int param_1);
char * FUN_00477ad0(char *param_1,char *param_2);
int FUN_0047e090(int param_1,char *param_2);
undefined * FUN_004a63f0(undefined4 param_1,undefined4 param_2);
int sprintf();

void FUN_004dc120(int param_1)

{
  struct {
    int cache1012;
    int cache1015;
    int cache1011;
    int cache1010;
    int cache100f;
    int cache2411;
    int cache100e;
    int cacheinitial;
    undefined1 temp1[32];
    undefined1 pad[68];
    int ptr;
    int row;
    undefined1 temp2[100];
    char text[252];
  } f;
  
  f.row = 0x7c;
  LoadStringA(DAT_006f7348,0xfe8,&DAT_006dace0,0xff);
  f.cacheinitial = (int)&DAT_006dace0;
  sprintf(f.text,f.cacheinitial,FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]],f.temp1));
  FUN_004039a0(f.text,0x78,f.row,0);
  f.row = f.row + 0x10;
  switch (*(uint *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)) {
  case 0:
  case 1:
    if (*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) == 1) {
      LoadStringA(DAT_006f7348,0x100e,&DAT_006dace0,0xff);
      f.cache100e = (int)&DAT_006dace0;
      FUN_004039a0(f.cache100e,0x78,100,0);
    }
    else {
      LoadStringA(DAT_006f7348,0x2411,&DAT_006dace0,0xff);
      f.cache2411 = (int)&DAT_006dace0;
      FUN_004039a0(f.cache2411,0x78,100,0);
    }
    FUN_0047e090(*(undefined4 *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c),f.temp2);
    LoadStringA(DAT_006f7348,0x100f,&DAT_006dace0,0xff);
    f.cache100f = (int)&DAT_006dace0;
    sprintf(f.text,f.cache100f,f.temp2);
    f.row = f.row + 0x10;
    FUN_004039a0(f.text,0x78,f.row,0);
    LoadStringA(DAT_006f7348,0x1010,&DAT_006dace0,0xff);
    f.cache1010 = (int)&DAT_006dace0;
    sprintf(f.text,f.cache1010,
            *(undefined4 *)(&DAT_005beb9e + DAT_0069c99c * 0x2a + param_1 * 0xb7c));
    f.row = f.row + 0x10;
    FUN_004039a0(f.text,0x78,f.row,0);
    if (*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c) == 1) {
      LoadStringA(DAT_006f7348,0x1011,&DAT_006dace0,0xff);
      f.cache1011 = (int)&DAT_006dace0;
      sprintf(f.text,f.cache1011,
              FUN_004a63f0(&DAT_0071a898,
                           *(undefined4 *)(&DAT_005beb9a + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
    }
    else {
      LoadStringA(DAT_006f7348,0x1015,&DAT_006dace0,0xff);
      f.cache1015 = (int)&DAT_006dace0;
      sprintf(f.text,f.cache1015,
              FUN_004a63f0(&DAT_0071a89c,
                           *(undefined4 *)(&DAT_005beb9a + DAT_0069c99c * 0x2a + param_1 * 0xb7c)));
    }
    f.row = f.row + 0x10;
    FUN_004039a0(f.text,0x78,f.row,0);
    f.ptr = (int)(&DAT_006b30e0 + FUN_00441770(param_1) * 0x14);
    LoadStringA(DAT_006f7348,0x1012,&DAT_006dace0,0xff);
    f.cache1012 = (int)&DAT_006dace0;
    sprintf(f.text,f.cache1012,f.ptr);
    FUN_004039a0(f.text,0x78,0x57,0);
    f.row = f.row + 0x20;
    break;
  }
  FUN_00427c40(f.ptr,0x122,f.row + 0x20,0xb);
  DAT_006dd4f8 = 0xb;
  FUN_004039a0(f.ptr,0x122,f.row + 0x32,0);
}
