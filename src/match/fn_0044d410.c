// MATCH: exact
// Oracle function at virtual address 0x0044d410. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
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

extern unsigned char DAT_0054ccb0;
extern int DAT_0057b2ea;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f04;
extern unsigned char DAT_00589f1c;
extern unsigned char DAT_00589f20;
extern unsigned char DAT_00589f21;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006a8a63;
extern unsigned char DAT_006a98db;
extern unsigned char DAT_006aa753;
extern int DAT_0071eaa4;
extern char s_sending_DP_MSG_NET_MACHINE_00717540[];
int FUN_0043c3a0(void);
int FUN_00444910(void);
int FUN_0044c070(void);
int FUN_00509b10(void);
bool FUN_005397a0(int param_1,undefined4 param_2,undefined4 param_3);
int memcpy();
int strcpy();

void FUN_0044d410(undefined1 param_1)

{
  struct frame {
    undefined4 network[50];
    uint index;
    int machine;
    undefined1 ac;
    undefined1 ab;
    undefined1 aa;
    undefined1 a9[136];
    undefined4 length;
    int counter;
    undefined1 pad[16];
    undefined4 result;
  } f;
  
  for (f.counter = 0; f.counter < 0xe; f.counter = f.counter + 1) {
    (&DAT_0069eb3b)[f.counter * 0xe78] = 0;
  }
  for (f.machine = 0; (DAT_0057b2ea + 0) > f.machine; f.machine = f.machine + 1) {
    f.index = (uint)(byte)(&DAT_00589f21)[f.machine * 0x22];
    (&DAT_0069f98a)[f.index * 0xe78] = (&DAT_00589f20)[f.machine * 0x22];
    (&DAT_0069eb3b)[f.index * 0xe78] = 1;
    f.length = 200;
    f.result = (*(int (__stdcall **)(int,int,undefined4 *,undefined4 *))(*(int *)DAT_0071eaa4 + 0x54))
                        (DAT_0071eaa4,*(undefined4 *)((int)&DAT_00589f1c + f.machine * 0x22),
                         f.network,&f.length);
    strcpy(&DAT_0054ccb0 + f.machine * 0x46,(char *)f.network[2]);
    FUN_00444910();
  }
  for (f.machine = 0; (DAT_0057b2ea + 0) > f.machine; f.machine = f.machine + 1) {
    strcpy(&DAT_00589f00 + f.machine * 0x22 + 4,
           &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[f.machine * 0xe78] * 0x14);
  }
  DAT_006aa753 = 2;
  DAT_006a98db = 2;
  DAT_006a8a63 = 2;
  FUN_0043c3a0();
  FUN_00509b10(s_sending_DP_MSG_NET_MACHINE_00717540);
  f.ac = 8;
  f.ab = (undefined1)DAT_0057b2ea;
  f.aa = param_1;
  memcpy(f.a9,&DAT_00589f00,0x88);
  FUN_005397a0(0xfb,&f.ac,0x8b);
  FUN_0044c070();
}
