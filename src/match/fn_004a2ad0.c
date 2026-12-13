// MATCH: exact
// Oracle function at virtual address 0x004a2ad0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define SEXT14(x) ((int)(byte)(x))
#define SEXT24(x) ((int)(short)(x))
#define SEXT12(x) ((short)(byte)(x))
#define ROUND(x) ((int)(x))
#define TRUNC(x) ((int)(x))
#define NAN(x) 0
#define halt_baddata() 0

extern int DAT_00638ba8;
extern char DAT_00638d00;
extern short DAT_00645d00;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char DAT_00715080;
extern short DAT_00718778;
extern char s_tracks_track_d_pcx_00718a74[];
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_004126e0(void);
int FUN_00412760(void);
int sprintf();

void FUN_004a2ad0(void)

{
  struct {
    int third;
    int second;
    int first;
    int counter;
    char buffer[52];
  } local_44;
  
  local_44.counter = 0;
  sprintf(local_44.buffer,s_tracks_track_d_pcx_00718a74,(int)DAT_00718778);
  if (DAT_00715080 != '\x12') {
    FUN_00411d80(local_44.buffer,4);
    FUN_004126e0();
    DAT_00715080 = '\x12';
  }
  else {
    FUN_00412760();
  }
  for (; local_44.counter < 0x1a; local_44.counter = local_44.counter + 1) {
    FUN_004091c0((int)*(short *)(local_44.counter * 0x606 - -10 + DAT_00638ba8),
                 (int)*(short *)(local_44.counter * 0x606 + DAT_00638ba8),
                 (int)*(short *)(local_44.counter * 0x606 - -2 + DAT_00638ba8),8,8,&DAT_00638d00);
    FUN_004037b0((int)*(short *)(local_44.counter * 0x606 + DAT_00638ba8),0x14,local_44.counter * 0xf + 0x14,0);
    FUN_004037b0((int)*(short *)(local_44.counter * 0x606 - -2 + DAT_00638ba8),0x46,local_44.counter * 0xf + 0x14,0);
  }
  LoadStringA(DAT_006f7348,0x1c0c,&DAT_006dace0,0xff);
  local_44.first = (int)&DAT_006dace0;
  FUN_004039a0(local_44.first,0xbe,0xfe,0);
  LoadStringA(DAT_006f7348,0x1c0d,&DAT_006dace0,0xff);
  local_44.second = (int)&DAT_006dace0;
  FUN_004039a0(local_44.second,0xbe,0xd6,0);
  LoadStringA(DAT_006f7348,0x1c0e,&DAT_006dace0,0xff);
  local_44.third = (int)&DAT_006dace0;
  FUN_004039a0(local_44.third,0x1cc,0x168,0);
  FUN_004037b0((int)DAT_00645d00,0x1cc,0x186,0);
}
