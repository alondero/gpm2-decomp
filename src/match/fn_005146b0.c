// MATCH: exact
// Oracle function at virtual address 0x005146b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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

extern unsigned int DAT_00638ba8;
extern char DAT_00645fca;
extern char DAT_0066d3b6;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006b4805;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071be80;
extern unsigned int DAT_0071be90;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_00487130(void);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int rand();
int sprintf();

void FUN_005146b0(int param_1)

{
#pragma pack(push, 1)
  struct {
    char * slot6;
    char * slot5;
    char * slot4;
    char * slot3;
    char * slot7;
    char * slot2;
    char * slot1;
    char * slot0;
    uint uVar2;
    char local_cc [200];
  } _f;
#pragma pack(pop)
  
  if (param_1 != 0) {
    FUN_0049d850(0x33,0x195,300,0x30);
  }
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x1c9c,&DAT_006dace0,0xff);
  _f.slot0 = &DAT_006dace0;
  FUN_004039a0(_f.slot0,0x33,0x195,0);
  DAT_006dd4f8 = 0xb;
  if (((&DAT_006b4805)[DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0] & 8) == 8) {
    LoadStringA(DAT_006f7348,0x3acb,&DAT_006dace0,0xff);
    _f.slot1 = &DAT_006dace0;
    FUN_004039a0(_f.slot1,0x6e,0x1a5,0);
  }
  else {
    if (DAT_0071be90 != -1) {
      LoadStringA(DAT_006f7348,0x1c9e,&DAT_006dace0,0xff);
      _f.slot2 = &DAT_006dace0;
      sprintf(_f.local_cc,_f.slot2,
              (&PTR_s_Electrical_System_0071d330)[(byte)(&DAT_0071be80)[DAT_0071be90]]);
      FUN_004039a0(_f.local_cc,0x6e,0x1a5,0);
      LoadStringA(DAT_006f7348,(rand() * 3) / 0x7fff + 0x896,&DAT_006dace0,0xff);
      _f.slot7 = &DAT_006dace0;
      FUN_004039a0(_f.slot7,0x6e,0x1b5,0);
    }
    else {
      _f.uVar2 = (uint)*(byte *)((uint)*(byte *)(DAT_0069c99c * 0x606 + 0x511 + DAT_00638ba8) * 3 +
                              DAT_0069c99c * 0x606 + 0x517 + DAT_00638ba8);
      if (FUN_00487130() != _f.uVar2) {
        if (_f.uVar2 == 6) {
          LoadStringA(DAT_006f7348,0x3b68,&DAT_006dace0,0xff);
          _f.slot3 = &DAT_006dace0;
          sprintf(_f.local_cc,_f.slot3);
        }
        else {
          LoadStringA(DAT_006f7348,0x3b69,&DAT_006dace0,0xff);
          _f.slot4 = &DAT_006dace0;
          sprintf(_f.local_cc,_f.slot4);
        }
        FUN_004039a0(_f.local_cc,0x6e,0x1a5,0);
      }
      else {
        if (DAT_00645fca == '\0') {
          LoadStringA(DAT_006f7348,(int)DAT_00645fca + 0x21ca,&DAT_006dace0,0xff);
          _f.slot5 = &DAT_006dace0;
          sprintf(_f.local_cc,_f.slot5);
        }
        else {
          LoadStringA(DAT_006f7348,(int)DAT_0066d3b6 + 0x21ca,&DAT_006dace0,0xff);
          _f.slot6 = &DAT_006dace0;
          sprintf(_f.local_cc,_f.slot6);
        }
        FUN_004039a0(_f.local_cc,0x6e,0x1a5,0);
      }
    }
  }
  if (param_1 != 0) {
    FUN_0044d6a0(0x33,0x195,300,0x30);
  }
}
