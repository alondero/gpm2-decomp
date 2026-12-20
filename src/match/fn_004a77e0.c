// MATCH: exact
// Oracle function at virtual address 0x004a77e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_005498d8;
extern int DAT_0057b294;
extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_006610f8;
extern int DAT_0069c994;
extern short DAT_0069cbb0;
extern short DAT_0069cbca;
extern short DAT_0069cbe4;
extern unsigned char DAT_0069eb3b;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00713cf0;
extern int DAT_00717610;
extern unsigned char DAT_00718b88;
extern unsigned char DAT_0071c800;
extern unsigned int _DAT_0054cb58;
extern char s_general_edy_00718b7c[];
extern char s_scruit_edy_00718b70[];
undefined4 FUN_00403340(LPCSTR param_1,LPVOID param_2,UINT param_3);
int FUN_00407550();
int FUN_004076e0(int a1, int a2);
int FUN_00407790(int a1, int a2);
int FUN_0044e0e0(int a1, int a2, int a3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044ea90(int a1);
int FUN_00450010(int param_1);
int FUN_004a2100(code *param_1);
int FUN_004a7c00(void);
int FUN_004a8000(void);
int FUN_004a8080(void);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_004f4b30(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_00507f90(int param_1);
int FUN_0050ada0();
int FUN_00533c90(int mode);


void FUN_004a77e0(void)

{
#pragma pack(push, 1)
  struct {
    int loop;
    int packet[7];
    int third;
    int second;
    int first;
    int tail[4];
  } f;
#pragma pack(pop)
  
  FUN_004f4b30();
  FUN_00533c90(0);
  DAT_0069c994 = 0;
  DAT_006610f8 = 0;
  FUN_00403340(s_scruit_edy_00718b70,DAT_00713cf0,0x6270);
  GetSystemMenu(DAT_006e932c,1);
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00403340(s_general_edy_00718b7c,DAT_006dc704,0x14a0);
  FUN_004a2100((void *)FUN_00407550);
  FUN_0044e0e0((void *)FUN_004a7c00,(void *)FUN_004a8080,(void *)FUN_00407550);
  FUN_0044e240(2,&DAT_00718b88,0x23a,0x199,2,0x400d,1,7,0);
  if (DAT_0057b2ee != 0) {
    FUN_00450010(1);
    DAT_0057b294 = 0;
    DAT_005498d8 = 0;
    _DAT_0054cb58 = DAT_005498d8;
    DAT_0071c800 = 1;
  }
  FUN_0044ea90(0);
  f.first = (int)DAT_0069cbb0;
  f.second = (int)DAT_0069cbca;
  f.third = (int)DAT_0069cbe4;
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    f.packet[0] = 0x4e;
    f.packet[1] = 0;
    f.packet[2] = 2;
    f.packet[3] = 0;
    f.packet[4] = 0;
    f.packet[5] = 0;
    f.packet[6] = 0;
    for (f.loop = 0; f.loop < (DAT_0057b2ea + 0); f.loop = f.loop + 1) {
      if (*(short *)(f.first * 0x606 + 0x24 + DAT_00638ba8) == f.loop) {
        f.packet[2] = 2;
      }
      else if ((*(short *)(f.second * 0x606 + 0x24 + DAT_00638ba8) == f.loop) ||
              (*(short *)(f.third * 0x606 + 0x24 + DAT_00638ba8) == f.loop)) {
        f.packet[2] = 3;
      }
      else {
        f.packet[2] = 5;
      }
    }
    FUN_00506c40(0x52,0,f.loop,0,f.packet,0x1c);
  }
  else {
    if ((&DAT_0069eb3b)[*(short *)(f.first * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01') {
      FUN_004b4010(0x4e,0,2,0,0,0,0);
    }
    else if (((&DAT_0069eb3b)[*(short *)(f.second * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == '\x01')
            || ((&DAT_0069eb3b)[*(short *)(f.third * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] ==
                '\x01')) {
      FUN_004b4010(0x4e,0,3,0,0,0,0);
    }
    else {
      FUN_004b4010(0x4e,1,5,0,0,0,0);
    }
  }
  FUN_00507f90(2000);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    FUN_00507f90(5000);
  }
  FUN_00407790((void *)FUN_004a8000,5);
  if (DAT_0057b2ee != 0) {
    if (DAT_0057b2e6 == 0) {
      f.tail[0] = 3;
      f.tail[1] = (int)DAT_0069cbb0;
      f.tail[2] = (int)DAT_0069cbca;
      f.tail[3] = (int)DAT_0069cbe4;
      FUN_00506c40(0x1d,0,0xfe,0,f.tail,0x10);
      FUN_0050ada0();
      DAT_00717610 = 1;
      FUN_004076e0((void *)FUN_004a8080,5000);
    }
    goto timer_done;
  }
  FUN_004076e0((void *)FUN_004a8080,10000);
timer_done:
  ;
}
