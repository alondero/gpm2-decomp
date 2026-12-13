// MATCH: exact
// Oracle function at virtual address 0x00446fe0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069eb33;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00715088;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_00717328;
extern unsigned char DAT_0071732c;
extern unsigned char DAT_00717330;
extern char s_abort_edy_0071730c[];
extern char s_custom_pcx_00717300[];
extern char s_resulcar_edy_00717318[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00447210(void);
int FUN_00447400(void);
int FUN_00450010(int param_1);

void FUN_00446fe0(void)

{
  struct {
    char *text;
    int local_14;
    int limit;
    int saved_y;
    int saved_x;
    int *out;
  } s;

  s.local_14 = 0;
  s.out = (int *)DAT_00713cf0;
  s.limit = 3;
  for (; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
    *s.out = (uint)(byte)(&DAT_0069eb33)[s.local_14 * 0xe78];
    s.out = s.out + 1;
  }
  DAT_0069c998 = 0xffffffff;
  DAT_0069c99c = 0;
  FUN_00411d80(s_custom_pcx_00717300,0x14);
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_abort_edy_0071730c,DAT_006dc704,0x3de0);
  FUN_00403340(s_resulcar_edy_00717318,DAT_006f7344,0xd200);
  LoadStringA(DAT_006f7348,0x1270,&DAT_006dace0,0xff);
  s.text = &DAT_006dace0;
  FUN_00405b30(s.text,0x184,0x100,0,FUN_00447210,FUN_00447400);
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  DAT_0071508c = DAT_0071508c | 0x20;
  s.saved_x = DAT_006e8eec;
  s.saved_y = DAT_006be744;
  DAT_006be744 = 0;
  DAT_006e8eec = DAT_006be744;
  FUN_00405f00(0,&DAT_00717328,0x23a,0x199,2,0x400d,1,1,0);
  FUN_00405f00(0,&DAT_0071732c,500,0x199,2,0x401b,1,3,0);
  FUN_00405f00(0,&DAT_00717330,0x1ae,0x199,2,0x61,1,5,0);
  FUN_00450010(DAT_00715088 + -1);
  DAT_006e8eec = s.saved_x;
  DAT_006be744 = s.saved_y;
  s.local_14 = 0;
  for (; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
    FUN_004066f0(s.local_14,0x14,s.local_14 * 0x1e + 0x41,0x140,s.local_14 * 0x1e + 0x5f);
  }
  FUN_00406770(0);
}
