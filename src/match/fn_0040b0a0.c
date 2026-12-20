// MATCH: exact
// Oracle function at virtual address 0x0040b0a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern short DAT_0069eb24;
extern char DAT_006b4710;
extern char DAT_006b4722;
extern short DAT_006b4724;
extern char DAT_006b472c;
extern char DAT_006b473e;
extern short DAT_006b4740;
extern char DAT_006b9550;
extern unsigned char DAT_006ba645;
extern char DAT_006ba6e3;
extern int DAT_006be73c;
extern int DAT_006dc704;
extern char DAT_00715428;
extern char DAT_0071542c;
extern char DAT_00715430;
extern unsigned char DAT_00716fc0;
extern char DAT_00716fc9;
extern char DAT_00716fca;
extern int DAT_0071760c;
int FUN_004082b0(int param_1,int param_2,int param_3,int param_4,byte param_5);
int FUN_0040b2f0();
int FUN_0040b310(void);
int FUN_0040bc70(void);
int FUN_0042bf40();
int FUN_0044e0e0(int a1, int a2, int a3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e780(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_0044ead0(int a1);
int FUN_00450010(int param_1);
int FUN_004508b0();
int FUN_004ab610(void);
int FUN_004b3bb0(void);


void FUN_0040b0a0(void)

{
  int local_8;
  
  local_8 = 0;
  DAT_006dc704 = DAT_006be73c;
  FUN_004082b0(0,0,0,0,4);
  if (DAT_0057b2ee != 0) {
    FUN_0042bf40();
  }
  DAT_006b9550 = DAT_0069eb24 & 7;
  DAT_006ba6e3 = 0;
  FUN_004b3bb0();
  DAT_006ba645 = 0;
  DAT_00645d02 = 0;
  FUN_0044e0e0((void *)FUN_0040b2f0,(void *)FUN_0040b310,(void *)FUN_0040bc70);
  for (; local_8 < 9; local_8 = local_8 + 1) {
    if ((byte)(&DAT_00716fc0)[local_8] > 1) {
      FUN_0044e780(local_8,(int)*(short *)(&DAT_006b4710 + local_8 * 2),
                   (int)*(short *)(&DAT_006b472c + local_8 * 2),0x3c,0x2c,local_8 + 0x31);
    }
    else {
      FUN_0044e240(0,&DAT_00715428,(int)*(short *)(&DAT_006b4710 + local_8 * 2),
                   (int)*(short *)(&DAT_006b472c + local_8 * 2),0,local_8 + 0x31,0,local_8 * 2 + 1,0
                  );
    }
  }
  local_8 = 9;
  if (1 < (byte)(&DAT_00716fc0)[local_8]) {
    FUN_0044e780(0xfffffffe,(int)*(short *)(&DAT_006b4710 + local_8 * 2),
                 (int)*(short *)(&DAT_006b472c + local_8 * 2),0x3c,0x2c,0x3d);
  }
  local_8 = 10;
  if (1 < (byte)(&DAT_00716fc0)[local_8]) {
    FUN_0044e780(0xfffffffd,(int)*(short *)(&DAT_006b4710 + local_8 * 2),
                 (int)*(short *)(&DAT_006b472c + local_8 * 2),0x3c,0x2c,0x2d);
  }
  else {
    FUN_0044e240(0,&DAT_0071542c,(int)DAT_006b4724,(int)DAT_006b4740,0,0x2d,0,0xfffffffb,0);
  }
  FUN_0044e240(0,&DAT_00715430,10,0x154,0,0x20,0,0xffffffff,0);
  if (DAT_0057b2ee != 0) {
    FUN_00450010(DAT_0071760c + -1);
  }
  if (FUN_004ab610() == 1) {
    FUN_00450010(DAT_0071760c + -1);
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
