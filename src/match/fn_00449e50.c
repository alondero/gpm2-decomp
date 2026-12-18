// MATCH: exact
// Oracle function at virtual address 0x00449e50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT12(a, b) (((unsigned int)(unsigned char)(a) << 16) | (short)(b))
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

extern unsigned char DAT_0069c8c4;
extern unsigned char DAT_0069c8cc;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00717398;
extern unsigned char DAT_007173a8;
extern unsigned char DAT_007173b8;
extern unsigned char DAT_007173c8;
extern unsigned char DAT_007173d8;
extern unsigned char DAT_007173e4;
extern unsigned char DAT_007173f0;
extern unsigned char DAT_00717414;
extern char s_f__gpm2_flis__s_cpal_fli_007173f8[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0043b8a0(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_004ed300(char *param_1,undefined4 param_2,int param_3,undefined4 param_4,undefined4 param_5, uint param_6,undefined4 param_7);
int sprintf();
int strcpy();

void FUN_00449e50(void)

{
  struct {
    int flag;
    undefined *local_3c[7];
    char local_20[20];
    char local_c[8];
  } f;
  
  f.local_3c[0] = &DAT_00717398;
  f.local_3c[1] = &(byte)DAT_007173a8;
  f.local_3c[2] = &(byte)DAT_007173b8;
  f.local_3c[3] = &DAT_007173c8;
  f.local_3c[4] = &DAT_007173d8;
  f.local_3c[5] = &DAT_007173e4;
  f.local_3c[6] = &DAT_007173f0;
  f.flag = 0;
  if (DAT_0069c8c4 >= 7) {
    f.local_c[0] = DAT_0069c8c4 + 0x3a;
    f.local_c[1] = 0;
  }
  else {
    strcpy(f.local_c,f.local_3c[DAT_0069c8c4]);
  }
  sprintf(f.local_20,s_f__gpm2_flis__s_cpal_fli_007173f8,f.local_c,DAT_0069c8cc + 0x41);
  FUN_00427b70(0,0,100,0x14,0xb);
  DAT_006dd4f8 = 10;
  FUN_004039a0(f.local_20,2,2,0);
  FUN_0044d6a0(0,0,100,0x14);
  if (FUN_004ed300(f.local_20,&DAT_00717414,10,0x9b,0x7e,0,(void *)FUN_00449e50) == 0) {
    if (0x13 < DAT_0069c8c4) {
      FUN_0043b8a0();
    }
    else {
      f.flag = 1;
    }
  }
  if (DAT_0069c8cc < 0xc) {
    DAT_0069c8cc++;

  }
  else {
    DAT_0069c8c4++;
    DAT_0069c8cc = '\0';

  }
  if (f.flag != 0) {
    FUN_00449e50();
  }
}
