// MATCH: exact
// Oracle function at virtual address 0x0047e8e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_006b7430;
extern unsigned int DAT_0071760c;
extern char DAT_007186e0;
extern char DAT_007186e4;
extern char DAT_007186e8;
extern char DAT_007186ec;
extern char DAT_007186f0;
extern char DAT_007186f4;
extern char DAT_007186f8;
extern char DAT_007186fc;
extern char DAT_00718700;
extern char DAT_00718704;
extern char DAT_00718708;
int FUN_0040bd00(void);
int FUN_0044e0e0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int FUN_0044e240(undefined4 param_1,undefined4 param_2,uint param_3,int param_4,int param_5, undefined4 param_6,undefined4 param_7,undefined4 param_8,uint param_9);
int FUN_0044e980(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_0044ead0(undefined4 param_1);
int FUN_0044fe20(int param_1,int param_2);
int FUN_004508b0(void);
int FUN_0047ec10(void);
int FUN_0047f4a0(void);

void FUN_0047e8e0(void)

{
  int local_64;
  int local_60;
  int local_5c [22];
  
  local_5c[0] = 0x31;
  local_5c[1] = 0x71;
  local_5c[2] = 0x32;
  local_5c[3] = 0x77;
  local_5c[4] = 0x33;
  local_5c[5] = 0x65;
  local_5c[6] = 0x34;
  local_5c[7] = 0x72;
  local_5c[8] = 0x35;
  local_5c[9] = 0x74;
  local_5c[10] = 0x36;
  local_5c[0xb] = 0x79;
  local_5c[0xc] = 0x37;
  local_5c[0xd] = 0x75;
  local_5c[0xe] = 0x38;
  local_5c[0xf] = 0x69;
  local_5c[0x10] = 0x39;
  local_5c[0x11] = 0x6f;
  local_5c[0x12] = 0x30;
  local_5c[0x13] = 0x70;
  local_64 = 0;
  FUN_0044e0e0(FUN_0047ec10,FUN_0047f4a0,FUN_0040bd00);
  FUN_0044e240(0,&DAT_007186e0,0x23a,0xd1,2,0,1,0xb,0);
  FUN_0044e240(0,&DAT_007186e4,0x23a,0x103,2,0,1,7,0);
  FUN_0044e240(0,&DAT_007186e8,0x23a,0x135,2,0,1,5,0);
  FUN_0044e240(0,&DAT_007186ec,0x23a,0x167,2,0,1,9,0);
  FUN_0044e240(0,&DAT_007186f0,0x23a,0x199,2,0x400d,1,1,0);
  FUN_0044e240(0,&DAT_007186f4,500,0x199,2,0x4027,1,0xd,0);
  if (DAT_0069c994 + 10 >= 0x1a) {
    FUN_0044fe20(DAT_0071760c + -1,0);
  }
  FUN_0044e240(0,&DAT_007186f8,0x1ae,0x199,2,0x4025,1,0xf,0);
  if (DAT_0069c994 + -10 < 0) {
    FUN_0044fe20(DAT_0071760c + -1,0);
  }
  FUN_0044e240(0,&DAT_007186fc,0x113,0x48,0,0x3d,0,0,8);
  FUN_0044e240(0,&DAT_00718700,0xff,0x48,0,0x2d,0,0,0x10);
  for (local_60 = 0; (local_60 < 10 && (DAT_0069c994 + local_60 < 0x1a)); local_60 = local_60 + 1) {
    local_5c[0x14] = 0xd2;
    local_5c[0x15] = local_64 * 0x14 + 0x9b;
    FUN_0044e240((&DAT_006b7430)[local_60],&DAT_00718704,0xdc + local_5c[0x14],local_5c[0x15] + -2,0,
                 local_5c[local_64 * 2],0,0,8);
    FUN_0044e240((&DAT_006b7430)[local_60],&DAT_00718708,local_5c[0x14] + 200,local_5c[0x15] + -2,0,
                 local_5c[local_64 * 2 + 1],0,0,0x10);
    FUN_0044e980((&DAT_006b7430)[local_60],local_5c[0x14] + 0x46,local_5c[0x15],0x82,0x10);
    local_64 = local_64 + 1;
  }
  FUN_004508b0();
  FUN_0044ead0(0);
}
