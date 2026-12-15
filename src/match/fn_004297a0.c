// MATCH: exact
// Oracle function at virtual address 0x004297a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define memcpy memcpy_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef memcpy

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

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006b7424;
extern unsigned int DAT_006b7568;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int atoi();
int atol();
int memcpy();

void FUN_004297a0(void)

{
  struct {
    char packet[2];
    char copy[54];
    int first;
    char *record;
    int second;
  } frame;
  
  frame.first = (uint)(byte)(&DAT_006adb21)[DAT_006b7568 * 0xae];
  frame.second = (uint)(byte)(&DAT_006adb22)[DAT_006b7568 * 0xae];
  frame.record = &DAT_0069eb30 + frame.first * 0xe78 + (frame.second + 4) * 0x34 + 0x3b4;
  frame.record[0x30] = 1;
  *frame.record = DAT_006b7424;
  frame.record[6] = (char)atoi(&DAT_00690a10 + 100);
  *(long *)(frame.record + 2) = atol(&DAT_00690a10 + 0x32);
  *(long *)(frame.record + 8) = atol(&DAT_00690a10 + 0x96);
  *(long *)(frame.record + 0xc) = atol(&DAT_00690a10 + 200);
  *(ushort *)(frame.record + 0x32) = (ushort)(byte)(&DAT_006adb29)[DAT_006b7568 * 0xae];
  if (DAT_0057b2ee != 0) {
    memcpy(frame.copy,frame.record,0x34);
    frame.packet[0] = (char)frame.first;
    frame.packet[1] = (char)(frame.second + 4);
    FUN_00506c40(0x4a,0,0xfe,0,frame.packet,0x36);
  }
}
