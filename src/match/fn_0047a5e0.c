// MATCH: exact
// Oracle function at virtual address 0x0047a5e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00718670;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
int FUN_004799b0(void);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
char * FUN_004a63f0(int param_1,int param_2);
int sprintf();

void FUN_0047a5e0(void)

{
  struct {
    int format4;
    int format3;
    int format2;
    int format1;
    int x;
    undefined1 team[32];
    int saved_mode;
    char text[100];
  } f;

  f.x = 0xea;
  f.saved_mode = DAT_0069c994;
  DAT_0069c994 = (uint)DAT_0067dc07;
  FUN_004799b0();
  DAT_0069c994 = f.saved_mode;
  FUN_0049d850(0xd6,0x136,0xfa,0x6b);
  FUN_00477ad0((&PTR_s_Alonso_Oil_0071e380)[DAT_0067dc07],f.team);
  LoadStringA(DAT_006f7348,0x1888,&DAT_006dace0,0xff);
  f.format1 = (int)&DAT_006dace0;
  sprintf(f.text,f.format1,f.team);
  FUN_004039a0(f.text,f.x,0x13a,0);
  LoadStringA(DAT_006f7348,0x1889,&DAT_006dace0,0xff);
  f.format2 = (int)&DAT_006dace0;
  sprintf(f.text,f.format2,
          FUN_004a63f0((int)&DAT_00718670,DAT_0067dc08),
          &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14);
  FUN_004039a0(f.text,f.x,0x14a,0);
  LoadStringA(DAT_006f7348,0x188a,&DAT_006dace0,0xff);
  f.format3 = (int)&DAT_006dace0;
  sprintf(f.text,f.format3);
  FUN_004039a0(f.text,f.x,0x15a,0);
  LoadStringA(DAT_006f7348,0x188b,&DAT_006dace0,0xff);
  f.format4 = (int)&DAT_006dace0;
  sprintf(f.text,f.format4);
  FUN_004039a0(f.text,f.x,0x168,0);
}
