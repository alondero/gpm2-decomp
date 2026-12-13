// MATCH: exact
// Oracle function at virtual address 0x00441060. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006b3d31;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int _DAT_00697430;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_004066f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_00406770(byte param_1);
int FUN_004411f0(void);
int FUN_00441380(void);
int FUN_00449fb0(byte param_1);


void FUN_00441060(void)

{
  int iVar1;

  int local_8;
  
  local_8 = 0;
  switch(DAT_0069c998) {
  case 1:
    _DAT_00697430 = (int)(char)(&DAT_006b3d31)[DAT_0069c99c * 0x4c];
    break;
  case 2:
    _DAT_00697430 = (int)(char)(&DAT_006ac4e1)[DAT_0069c99c * 0x4c];
    break;
  case 3:
    _DAT_00697430 = (int)(char)(&DAT_006ad151)[DAT_0069c99c * 0x4c];
    break;
  case 4:
    _DAT_00697430 = (int)(char)(&DAT_0069d241)[DAT_0069c99c * 0x4e];
    break;
  }
  LoadStringA(DAT_006f7348,0x11f8,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
  FUN_00405b30(iVar1,0xfc,0x168,8,FUN_004411f0,FUN_00441380);
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (; local_8 < 0xd; local_8 = local_8 + 1) {
    FUN_004066f0(local_8,DAT_006e8eec + 0x14,local_8 * 0x12 + 100,DAT_006e8eec + 0x96,
                 local_8 * 0x12 + 0x74);
  }
  FUN_00406770(0);
}
