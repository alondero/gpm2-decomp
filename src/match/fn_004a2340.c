// MATCH: exact
// Oracle function at virtual address 0x004a2340. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern char DAT_00638bb0;
extern short DAT_0066d26a;
extern short DAT_0066d3b4;
extern short DAT_00678a00;
extern char DAT_00678a02;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715080;
extern char DAT_00718a4c;
extern char DAT_00718a50;
extern char DAT_00718a54;
extern char DAT_00718a58;
extern char DAT_00718a5c;
extern char DAT_00718a60;
extern char DAT_00718a64;
extern char DAT_00718a68;
extern char DAT_00718a6c;
extern char DAT_00718a70;
int FUN_00407550(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
undefined4 FUN_004a1b80(int param_1,int param_2);
int FUN_004a2ad0(void);
int FUN_004a2ce0(void);
int FUN_00518b90(void);

void FUN_004a2340(void)

{
  struct {
    int text7;
    int text6;
    int text5;
    int text4;
    int text3;
    int text2;
    int text1;
    uint local_10;
    uint result;
    int local_8;
  } s;
  
  s.local_10 = 0;
  DAT_006dc704 = DAT_006e8ed0;
  FUN_00518b90();
  DAT_00715080 = 0;
  DAT_0066d3b4 = DAT_00678a00 * 2;
  LoadStringA(DAT_006f7348,0x1c09,&DAT_006dace0,0xff);
  s.text1 = (int)&DAT_006dace0;
  if (MessageBoxA(DAT_006e932c,s.text1,&DAT_00718a4c,4) == 6) {
    for (; (int)s.local_10 < 0x1a; s.local_10 = s.local_10 + 1) {
      *(short *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) = DAT_0066d3b4 - ((int)s.local_10 * 0xc + 2);
      *(short *)(s.local_10 * 0x606 + DAT_00638ba8) =
           (&DAT_00678a00)[*(short *)(s.local_10 * 0x606 + 4 + DAT_00638ba8)] + -4;
      *(short *)(s.local_10 * 0x606 + 2 + DAT_00638ba8) =
           *(short *)(&DAT_00678a02 + *(short *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) * 2) + -0xd;
      *(undefined2 *)(s.local_10 * 0x606 + 10 + DAT_00638ba8) = 4;
      if ((s.local_10 & 1) != 0) {
        *(undefined2 *)(s.local_10 * 0x606 + 0x62 + DAT_00638ba8) = 4;
        *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8) = 4;
      }
      else {
        *(undefined2 *)(s.local_10 * 0x606 + 0x62 + DAT_00638ba8) = 0xfffc;
        *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8) = 0xfffc;
      }
      s.result = FUN_004a1b80(s.local_10,(int)*(short *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8));
      *(undefined2 *)(s.local_10 * 0x606 + DAT_00638ba8) = ((undefined2 *)&s.result)[0];
      *(undefined2 *)(s.local_10 * 0x606 + 2 + DAT_00638ba8) = ((undefined2 *)&s.result)[1];
    }
  }
  else {
    s.local_8 = 0;
    for (; (int)s.local_10 < (int)DAT_0066d26a; s.local_10 = s.local_10 + 1) {
      *(undefined2 *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 2 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 10 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 0x62 + DAT_00638ba8) =
           *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8);
    }
    s.local_8 = 0x82;
    for (; (int)s.local_10 < 3; s.local_10 = s.local_10 + 1) {
      *(undefined2 *)(s.local_10 * 0x606 + 4 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 2 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 10 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + s.local_8 * 2);
      s.local_8 = s.local_8 + 1;
      *(undefined2 *)(s.local_10 * 0x606 + 0x62 + DAT_00638ba8) =
           *(undefined2 *)(s.local_10 * 0x606 + 0x66 + DAT_00638ba8);
    }
  }
  DAT_0066d26a = 0x27;
  FUN_0044e0e0(FUN_004a2ad0,FUN_004a2ce0,FUN_00407550);
  FUN_0044e240(3,&DAT_00718a50,0x1ce,0x18e,0,0x70,0,5,0);
  FUN_0044e240(4,&DAT_00718a54,400,0x5a,2,0x4025,3,0,0x10);
  FUN_0044e240(5,&DAT_00718a58,0x1ae,0x5a,2,0x4027,3,0,8);
  FUN_0044e240(6,&DAT_00718a5c,500,0x5a,2,0x4026,3,0,0x10);
  FUN_0044e240(7,&DAT_00718a60,0x212,0x5a,2,0x4028,3,0,8);
  LoadStringA(DAT_006f7348,0x1174,&DAT_006dace0,0xff);
  s.text2 = (int)&DAT_006dace0;
  FUN_0044e240(8,s.text2,0xdc,0x36,2,0x6c,1,0,0);
  LoadStringA(DAT_006f7348,0x1175,&DAT_006dace0,0xff);
  s.text3 = (int)&DAT_006dace0;
  FUN_0044e240(9,s.text3,0x122,0x36,2,0x73,1,0,0);
  LoadStringA(DAT_006f7348,0x1174,&DAT_006dace0,0xff);
  s.text4 = (int)&DAT_006dace0;
  FUN_0044e240(0x12,s.text4,0xdc,0xe,2,0x6c,1,0,0);
  LoadStringA(DAT_006f7348,0x1175,&DAT_006dace0,0xff);
  s.text5 = (int)&DAT_006dace0;
  FUN_0044e240(0x13,s.text5,0x122,0xe,2,0x73,1,0,0);
  LoadStringA(DAT_006f7348,0x1c0a,&DAT_006dace0,0xff);
  s.text6 = (int)&DAT_006dace0;
  FUN_0044e240(10,s.text6,0x3c,0x37,2,0x72,3,0,0);
  LoadStringA(DAT_006f7348,0x1c0b,&DAT_006dace0,0xff);
  s.text7 = (int)&DAT_006dace0;
  FUN_0044e240(0xb,s.text7,0x168,0xf,2,0x70,3,0,0);
  FUN_0044e980(999,0,0,6,4);
  FUN_0044e240(0xf,&DAT_00718a64,500,0x3c,2,0x2d,3,0,0x10);
  FUN_0044e240(0x10,&DAT_00718a68,0x212,0x3c,2,0x3d,3,0,8);
  FUN_0044e240(0x19,&DAT_00718a6c,400,0x3c,2,0x71,3,0,0x10);
  FUN_0044e240(0x1a,&DAT_00718a70,0x1ae,0x3c,2,0x77,3,0,8);
  FUN_0044e980(0xc,0,0,0x280,0x1e0);
  FUN_0044ead0(0);
}
