// MATCH: exact
// Oracle function at virtual address 0x004a7c00. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_006610f8;
extern unsigned int DAT_0069c994;
extern unsigned short DAT_0069cbb0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_00713cf0;
extern char s_helm1_edy_00718b9c[];
extern char s_im0013_3_pcx_00718b8c[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_004039a0();
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
char * FUN_0040f7c0(int param_1,char *param_2);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
uint FUN_00414580(int param_1);
int FUN_004a7e80(int param_1,int param_2,int param_3,uint param_4);
char * FUN_00520450(char *param_1);

void FUN_004a7c00(void)

{
  struct {
    int temp;
    int row;
    int loop;
    undefined1 text[100];
  } f;
  
  f.row = 0;
  FUN_00411d80(s_im0013_3_pcx_00718b8c,4);
  for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
    f.row = (int)(short)(&DAT_0069cbb0)[f.loop * 0xd];
    FUN_004a7e80((int)*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8),
                 *(undefined1 *)(f.row * 0x606 + 0x26 + DAT_00638ba8),f.loop,0x7fff);
    f.temp = FUN_00520450(FUN_004087b0((int)*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8)));
    DAT_006dd4f8 = 10;
    FUN_00403d00(f.temp,f.loop * 0xd6 + 0x72,0xb,9);
    DAT_006dd4f8 = 0xdc;
    FUN_00403d00(f.temp,f.loop * 0xd6 + 0x70,9,9);
    if ((&DAT_0069eb3b)[*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
      DAT_0069c994 = (int)*(short *)(f.row * 0x606 + 0xc + DAT_00638ba8);
    }
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(FUN_0040f7c0(f.loop + 1,f.text),f.loop * 0xd6 + 0x37,0x19a,9);
    FUN_00403460(s_helm1_edy_00718b9c,DAT_006f7344,0x1000,FUN_00414580((int)*(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8)));
    FUN_004091c0(0,f.loop * 0xd6 + 0x78,0x108,0x40,0x40,DAT_006f7344);
  }
  DAT_0069c994 = DAT_0069c994 * 0xd6;
  DAT_0069c994 = DAT_0069c994 + 0x8c;
  FUN_004126e0();
  FUN_004091c0(DAT_006610f8,DAT_0069c994,100,0x46,0x3c,DAT_00713cf0);
}
