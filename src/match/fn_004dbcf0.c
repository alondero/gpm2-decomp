// MATCH: exact
// Oracle function at virtual address 0x004dbcf0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
int sprintf();

void FUN_004dbcf0(int param_1)

{
  struct {
    int cachen5;
    int cachen4;
    int cachen3;
    int cachen2;
    int cachen1;
    int cachez3;
    int cachez2;
    int cachez1;
    int cache1;
    undefined1 temp[32];
    int row;
    char text[200];
  } f;
  
  f.row = 0x7c;
  LoadStringA(DAT_006f7348,0xfe8,&DAT_006dace0,0xff);
  f.cache1 = (int)&DAT_006dace0;
  sprintf(f.text,f.cache1,FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]],f.temp));
  FUN_004039a0(f.text,0x78,f.row,0);
  f.row = f.row + 0x10;
  switch (*(int *)(&DAT_005beb92 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)) {
  case 0:
    LoadStringA(DAT_006f7348,4000,&DAT_006dace0,0xff);
    f.cachez1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachez1,0x78,100,0);
    LoadStringA(DAT_006f7348,0xfa1,&DAT_006dace0,0xff);
    f.cachez2 = (int)&DAT_006dace0;
    sprintf(f.text,f.cachez2,
            (&PTR_s_Alonso_Oil_0071e380)
            [*(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)]);
    FUN_004039a0(f.text,0x78,0x57,0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348,0xfa2,&DAT_006dace0,0xff);
    f.cachez3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachez3,0x78,f.row,0);
    break;
  default:
    LoadStringA(DAT_006f7348,0x1004,&DAT_006dace0,0xff);
    f.cachen1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachen1,0x78,100,0);
    LoadStringA(DAT_006f7348,0x1005,&DAT_006dace0,0xff);
    f.cachen2 = (int)&DAT_006dace0;
    sprintf(f.text,f.cachen2,
            (&PTR_s_Alonso_Oil_0071e380)
            [*(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)]);
    FUN_004039a0(f.text,0x78,0x57,0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348,0x1006,&DAT_006dace0,0xff);
    f.cachen3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachen3,0x78,f.row,0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348,0x1007,&DAT_006dace0,0xff);
    f.cachen4 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachen4,0x78,f.row,0);
    f.row = f.row + 0x10;
    LoadStringA(DAT_006f7348,0x1008,&DAT_006dace0,0xff);
    f.cachen5 = (int)&DAT_006dace0;
    FUN_004039a0(f.cachen5,0xdc,f.row,0);
    break;
  }
  FUN_00427c40((&PTR_s_Roger_Entwhistle_0071e588)
               [*(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)],0x122,
               f.row + 0x20,0xb);
  DAT_006dd4f8 = 0xb;
  FUN_004039a0((&PTR_s_Roger_Entwhistle_0071e588)
               [*(int *)(&DAT_005beb96 + DAT_0069c99c * 0x2a + param_1 * 0xb7c)],0x122,
               f.row + 0x32,0);
}
