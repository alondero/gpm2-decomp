// MATCH: exact
// Oracle function at virtual address 0x004a39e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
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

extern int DAT_00638ba8;
extern char DAT_00638bb0;
extern short DAT_00678a00;
extern char DAT_00678a02;
extern char DAT_006be700;
extern short DAT_00718778;
extern char s_tracks_track_d_ttd_00718a88[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
undefined4 FUN_00403510(LPCSTR param_1,LPCCH param_2,UINT param_3);
int FUN_004130c0(void);
int FUN_0044ead0(undefined4 param_1);
undefined4 FUN_004a1b80(int param_1,int param_2);
int sprintf();
int strcpy();

void FUN_004a39e0(int param_1)

{
  struct {
    int row;
    int helper_result;
    char text[40];
    int count;
    int packed_index;
    int dead_constant;
    int unpack_index;
  } frame;
  
  frame.row = 0;
  frame.count = 3;
  frame.packed_index = 0x82;
  frame.dead_constant = 0x12;
  frame.dead_constant = 0x104;
  sprintf(frame.text,s_tracks_track_d_ttd_00718a88,(int)DAT_00718778);
  if ((param_1 == 1) || (param_1 == 2)) {
    frame.count = 0x1a;
    frame.packed_index = 0;
  }
  frame.unpack_index = frame.packed_index;
  for (; frame.row < frame.count; frame.row = frame.row + 1) {
    frame.helper_result = FUN_004a1b80(frame.row,(int)*(short *)(frame.row * 0x606 + 0x62 + DAT_00638ba8));
    *(undefined2 *)(&DAT_00638bb0 + frame.packed_index * 2) =
         *(undefined2 *)(frame.row * 0x606 + 4 + DAT_00638ba8);
    frame.packed_index = frame.packed_index + 1;
    *(undefined2 *)(&DAT_00638bb0 + frame.packed_index * 2) =
         *(undefined2 *)(frame.row * 0x606 + DAT_00638ba8);
    frame.packed_index = frame.packed_index + 1;
    *(undefined2 *)(&DAT_00638bb0 + frame.packed_index * 2) =
         *(undefined2 *)(frame.row * 0x606 + 2 + DAT_00638ba8);
    frame.packed_index = frame.packed_index + 1;
    *(undefined2 *)(&DAT_00638bb0 + frame.packed_index * 2) =
         *(undefined2 *)(frame.row * 0x606 + 10 + DAT_00638ba8);
    frame.packed_index = frame.packed_index + 1;
    *(undefined2 *)(&DAT_00638bb0 + frame.packed_index * 2) =
         *(undefined2 *)(frame.row * 0x606 + 0x62 + DAT_00638ba8);
    frame.packed_index = frame.packed_index + 1;
  }
  strcpy(&DAT_006be700,frame.text);
  FUN_004130c0(0);
  if ((param_1 == 2) || (param_1 == 4)) {
    FUN_00403510(&DAT_006be700,&DAT_00638bb0,0x140);
  }
  else {
    FUN_00403340(&DAT_006be700,&DAT_00638bb0,0x140);
  }
  if ((param_1 == 1) || (param_1 == 3)) {
    for (frame.row = 0; frame.row < frame.count; frame.row = frame.row + 1) {
      *(undefined2 *)(frame.row * 0x606 + 4 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + frame.unpack_index * 2);
      frame.unpack_index = frame.unpack_index + 1;
      *(undefined2 *)(frame.row * 0x606 + DAT_00638ba8) =
           (&DAT_00678a00)[*(short *)(frame.row * 0x606 + 4 + DAT_00638ba8)];
      *(undefined2 *)(frame.row * 0x606 + 2 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00678a02 + *(short *)(frame.row * 0x606 + 4 + DAT_00638ba8) * 2);
      frame.unpack_index = frame.unpack_index + 2;
      *(undefined2 *)(frame.row * 0x606 + 10 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + frame.unpack_index * 2);
      frame.unpack_index = frame.unpack_index + 1;
      *(undefined2 *)(frame.row * 0x606 + 0x62 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + frame.unpack_index * 2);
      frame.unpack_index = frame.unpack_index + 1;
    }
  }
  FUN_0044ead0(0);
}
