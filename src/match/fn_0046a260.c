// MATCH: exact
// Oracle function at virtual address 0x0046a260. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_00692f70;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b4796;
extern char DAT_006b4798;
extern char DAT_006b47aa;
extern char DAT_006b47f6;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_0071760c;
extern char DAT_00717be8;
extern char DAT_00717bec;
extern char DAT_00717bf0;
extern char DAT_00717bf4;
extern char DAT_00717bf8;
extern char DAT_00717bfc;
extern char DAT_00717c00;
extern char DAT_00717c04;
extern char DAT_00717c08;
extern char DAT_00717c0c;
extern char DAT_00717c10;
extern char DAT_00717c14;
extern char DAT_00717c18;
extern char DAT_00717c1c;
extern char DAT_00717c20;
extern char DAT_00717c24;
extern char DAT_00717c28;
extern char DAT_00717c2c;
extern char DAT_00717c30;
extern char DAT_00717c34;
extern char DAT_00717c38;
extern char DAT_00717c3c;
extern char DAT_00717c40;
extern char DAT_00717c44;
extern char DAT_00717c48;
extern char DAT_00717c4c;
extern char DAT_00717c50;
extern char DAT_00717c54;
extern char DAT_00717c58;
extern char DAT_00717c5c;
extern char DAT_00717c60;
extern char DAT_00717c64;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_0046aad0(void);
int FUN_0046ac90(void);
int FUN_0046b130(void);
int FUN_0046f600(int param_1,int param_2,int param_3,int param_4,int param_5,undefined4 param_6, char *param_7,undefined4 param_8);
int sprintf();

void FUN_0046a260(void)

{
  int local_d0;
  char local_cc [200];
  
  DAT_006dc704 = DAT_006e8ed0;
  if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
    FUN_0044e0e0(FUN_0046ac90,FUN_0046b130,FUN_00407550);
  }
  else {
    FUN_0044e0e0(FUN_0046ac90,FUN_0046b130,FUN_0040bd00);
  }
  FUN_0044e240(2,&DAT_00717be8,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044e240(2,&DAT_00717bec,0x23a,0x167,2,0x73,1,5,0);
  if (DAT_00645d02 == 6) {
    FUN_00450010(DAT_0071760c + -1);
    FUN_0044e240(2,&DAT_00717bf0,0x23a,0x167,2,0x61,1,7,0);
  }
  else {
    FUN_0044e240(2,&DAT_00717bf4,0x23a,0x135,2,0x6c,1,3,0);
  }
  FUN_0044e240(0,&DAT_00717bf8,0x92,0x1a9,0,0x20,0,0,2);
  if (DAT_00645d02 == 5) {
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_0044e240(2,&DAT_00717bfc,0x23a,0x103,2,99,1,7,0);
  FUN_0044e240(2,&DAT_00717c00,0x23a,0x9f,2,0x74,1,9,0);
  FUN_0044e240(2,&DAT_00717c04,0x23a,0xd1,2,0x74,1,0xd,0);
  if ((DAT_00645d02 == 7) || (DAT_00645d02 == 5)) {
    FUN_00450010(DAT_0071760c + -1);
    FUN_00450010(DAT_0071760c + -2);
  }
  FUN_0044e240(2,&DAT_00717c08,500,0x199,2,0x61,0,0xb,0);
  if ((DAT_00645d02 == 7) || (DAT_00645d02 == 0)) {
    FUN_00450010(DAT_0071760c + -1);
  }
  if (DAT_00645d02 == 6) {
    FUN_00450010(DAT_0071760c + -3);
    FUN_00450010(DAT_0071760c + -2);
    FUN_00450010(DAT_0071760c + -1);
  }
  sprintf(local_cc,&DAT_00717c0c,
          (int)*(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  FUN_0044e240(1,&DAT_00717c10,0x4a,0x8c,4,0x4026,0,0,8);
  FUN_0044e240(2,&DAT_00717c14,0x36,0x8c,4,0x4028,0,0,0x10);
  FUN_0046f600(0x13,0x8c,0x35,0xa0,0,3,local_cc,0);
  *(undefined4 *)(&DAT_00692f9c + (DAT_0071760c + -1) * 0x40) = 4;
  FUN_0044e980(3,0x69,0x66,0x65,0x3c);
  sprintf(local_cc,&DAT_00717c18,
          (int)*(short *)(&DAT_006b4796 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  FUN_0044e240(0xb,&DAT_00717c1c,0xa8,199,4,0x4026,0,0,8);
  FUN_0044e240(0xc,&DAT_00717c20,0x94,199,4,0x4028,0,0,0x10);
  FUN_0046f600(0x94,0xdc,0xbc,0xee,0,3,local_cc,0);
  *(undefined4 *)(&DAT_00692f9c + (DAT_0071760c + -1) * 0x40) = 0xd;
  FUN_0044e980(0xe,0xc5,0xb9,0x41,0x41);
  sprintf(local_cc,&DAT_00717c24,
          (int)*(short *)(&DAT_006b4798 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  FUN_0044e240(0x15,&DAT_00717c28,0x15b,199,4,0x4026,0,0,8);
  FUN_0044e240(0x16,&DAT_00717c2c,0x147,199,4,0x4028,0,0,0x10);
  FUN_0046f600(0x147,0xdc,0x16d,0xee,0,3,local_cc,0);
  *(undefined4 *)(&DAT_00692f9c + (DAT_0071760c + -1) * 0x40) = 0x17;
  FUN_0044e980(0x18,0x179,0xb9,0x3c,0x3c);
  FUN_0044e980(0x20,0x1c1,0x106,0x5a,0x5a);
  FUN_0044e240(0x1e,&DAT_00717c30,0x19f,0x147,4,0x4026,0,0,8);
  FUN_0044e240(0x1f,&DAT_00717c34,0x18b,0x147,4,0x4028,0,0,0x10);
  FUN_0044e980(0x23,0x20,0x165,0x1fd,0x15);
  FUN_0044e240(0x24,&DAT_00717c38,0x19f,0x17a,0,0,0,0,8);
  FUN_0044e240(0x25,&DAT_00717c3c,0x18b,0x17a,0,0,0,0,0x10);
  FUN_0044e980(0x34,6,0xb4,0x14,0xa4);
  FUN_0044e240(0x32,&DAT_00717c40,0x2f,0x147,0,0,0,0,8);
  FUN_0044e240(0x33,&DAT_00717c44,0x1b,0x147,0,0,0,0,0x10);
  FUN_0044e240(0x28,&DAT_00717c48,0xfc,0x147,0,0,0,0,8);
  FUN_0044e240(0x29,&DAT_00717c4c,0xe8,0x147,0,0,0,0,0x10);
  sprintf(local_cc,&DAT_00717c50,
          (int)*(short *)(&DAT_006b47f6 + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0));
  FUN_0046f600(0xb8,0x147,0xe7,0x15b,0,3,local_cc,0);
  *(undefined4 *)(&DAT_00692f9c + (DAT_0071760c + -1) * 0x40) = 0x2a;
  FUN_0044e240(0x3c,&DAT_00717c54,0x43,0x39,1,0,0,0x57,0x8000);
  if (((DAT_00645d02 == 5) || (DAT_00645d02 == 6)) || (DAT_00645d02 == 7)) {
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_0044e240(0x46,&DAT_00717c58,0x1f9,0x3f,1,0,0,0,0x20);
  FUN_0044e240(0x47,&DAT_00717c5c,0x1f9,0x86,1,0,0,0,0x20);
  FUN_0044e240(0x48,&DAT_00717c60,0x178,0x3f,1,0,0,0,0x20);
  FUN_0044e240(0x49,&DAT_00717c64,0x178,0x86,1,0,0,0,0x20);
  FUN_0046aad0();
  if (DAT_00645d02 == 6) {
    for (local_d0 = 5; local_d0 < (DAT_0071760c + 0); local_d0 = local_d0 + 1) {
      if ((*(int *)(&DAT_00692f70 + local_d0 * 0x40) == 9) ||
         (*(int *)(&DAT_00692f70 + local_d0 * 0x40) == 3)) {
        FUN_00450010(local_d0);
      }
    }
    FUN_00450010(5);
  }
  if (DAT_00645d02 == 0) {
    FUN_004508b0();
  }
  FUN_0044ead0(0);
}
