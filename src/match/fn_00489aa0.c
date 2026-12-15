// MATCH: exact
// Oracle function at virtual address 0x00489aa0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00645d00;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0067d82c;
extern unsigned char DAT_0069eb3b;
int FUN_004823f0(undefined4 param_1,int param_2);
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_004a1f20(int param_1,int param_2);
int FUN_0051f4e0(int param_1,int param_2);
int FUN_00532960(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);

void FUN_00489aa0(undefined4 param_1,int param_2)

{
  struct {
    int result;
    int dead14;
    int dead10;
    int saved;
    int dead8;
    int dead4;
  } frame;
  
  frame.dead4 = 0;
  frame.dead14 = 0;
  frame.dead8 = 0;
  frame.dead10 = 0;
  frame.saved = (int)DAT_00645d00;
  DAT_00645d00 = 0xffff;
  frame.result = FUN_004a1f20(param_1,param_2);
  DAT_00645d00 = frame.saved;
  if (frame.result == -1) {
    param_1 = 2;
    DAT_00645d00 = 0xffff;
    frame.result = FUN_004a1f20(param_1,param_2);
    DAT_00645d00 = frame.saved;
    if (frame.result == -1) return;
  }
  FUN_0051f4e0(frame.result,(int)*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8));
  DAT_0067d82c++;

  (&DAT_006515a0)[*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8)] = 0;
  *(undefined1 *)(frame.result * 0x606 + 0x18 + DAT_00638ba8) = 0;
  *(undefined2 *)(frame.result * 0x606 + 0x506 + DAT_00638ba8) = 0;
  *(undefined2 *)(frame.result * 0x606 + 0x78 + DAT_00638ba8) = 0;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
    FUN_00532960(0,frame.result,5,(int)*(short *)(frame.result * 0x606 + 0x78 + DAT_00638ba8),0);
  }
  *(short *)(frame.result * 0x606 + 0x74 + DAT_00638ba8) =
       *(short *)(frame.result * 0x606 + 0x74 + DAT_00638ba8) & 0xffffffef;
  *(undefined2 *)(frame.result * 0x606 + 6 + DAT_00638ba8) = 0x85;
  (&DAT_006515fa)[param_2 * 0x62]++;

  if ((&DAT_0069eb3b)[*(short *)(frame.result * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 0) {
    *(undefined1 *)(frame.result * 0x606 + 0x7e + DAT_00638ba8) = 5;
    if (DAT_0066dc37 == 1) {
      *(undefined1 *)(frame.result * 0x606 + 0x7e + DAT_00638ba8) = 0x14;
    }
    goto session_flags;
  }
session_flags:
  ;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != param_2)) goto skip_session;
  if (DAT_00645d00 == frame.result) {
    FUN_00482840(0xffff,1);
    FUN_004823f0(0,1);
  }
skip_session:
  ;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    FUN_00532960(1,frame.result,0x70,(int)*(short *)(frame.result * 0x606 + 6 + DAT_00638ba8),
                 *(undefined1 *)(frame.result * 0x606 + 0x514 + DAT_00638ba8));
  }
}
