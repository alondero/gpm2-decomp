// MATCH: exact
// Oracle function at virtual address 0x0041db30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069d25e;
extern char DAT_006ac4fc;
extern char DAT_006ad16c;
extern char DAT_006b3d4c;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004253d0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_0044d670(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_0041db30(byte param_1)

{
  struct {
    int loop;
    int value;
    int colourbase;
  } frame;
  
  for (frame.loop = 0; frame.loop < 5; frame.loop = frame.loop + 1) {
    switch ((int)(char)DAT_006e9328) {
    case 4:
      frame.value = (int)*(short *)(&DAT_006b3d4c + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
      break;
    case 5:
      frame.value = (int)*(short *)(&DAT_006ac4fc + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
      break;
    case 6:
      frame.value = (int)*(short *)(&DAT_006ad16c + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4c);
      break;
    case 7:
      frame.value = (int)*(short *)(&DAT_0069d25e + (4 - frame.loop) * 2 + DAT_006e8b04 * 0x4e);
      break;
    }
    frame.colourbase = (4 - frame.loop) * 6;
    FUN_004253d0(0x82,frame.loop * 0x14 + 0x112,0x2d,0xd,frame.value,frame.colourbase + 3,0);
    DAT_006dd4f8 = 0xb;
    FUN_004037b0(frame.value,0x96,frame.loop * 0x14 + 0x112,0);
  }
  _asm test byte ptr [ebp + 8], 2
  _asm je editor_keys_done
  FUN_0044d670(0x82,0x112,0xaf,0x188);
editor_keys_done:
  ;
}
