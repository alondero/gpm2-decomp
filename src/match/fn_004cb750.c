// MATCH: exact
// Oracle function at virtual address 0x004cb750. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_005c94e0;
extern unsigned char DAT_005c94e4;
extern int DAT_005ca010;
extern unsigned char DAT_005ca014;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
undefined * FUN_004087b0(int param_1);
int FUN_0044d8a0(undefined4 param_1,LPCSTR param_2,LPCSTR param_3,uint param_4);
char * FUN_00477ad0(char *param_1,char *param_2);
int sprintf();

void FUN_004cb750(void)

{
  struct head_frame {
    char *local_23c;
    char *local_238;
    char *local_234;
    char *local_230;
    char *local_22c;
    int local_228;
  } ww;
  int jj;
  struct mid_frame {
    undefined1 local_220 [132];
    int local_19c;
    UINT local_198;
    int *local_194;
  } mm;
  char pp [400];  
  mm.local_194 = &DAT_005ca010 + 1;
  for (jj = 0; jj < DAT_005ca010; jj = jj + 1) {
    mm.local_19c = *mm.local_194;
    mm.local_194 = mm.local_194 + 1;
    ww.local_228 = *mm.local_194;
    mm.local_194 = mm.local_194 + 1;
    switch(mm.local_19c) {
    case 0:
      FUN_00477ad0(&DAT_006b10e0 + ww.local_228 * 0x14,mm.local_220);
      mm.local_198 = 0x23fd;
      break;
    case 1:
      FUN_00477ad0(&DAT_006aceb0 + ww.local_228 * 0x14,mm.local_220);
      mm.local_198 = 0x23fe;
      break;
    case 2:
      FUN_00477ad0(&DAT_0069dc50 + ww.local_228 * 0x14,mm.local_220);
      mm.local_198 = 0x23ff;
      break;
    case 3:
      FUN_00477ad0(&DAT_006b30e0 + ww.local_228 * 0x14,mm.local_220);
      mm.local_198 = 0x2400;
      break;
    }
    LoadStringA(DAT_006f7348,mm.local_198,&DAT_006dace0,0xff);
    ww.local_22c = &DAT_006dace0;
    sprintf(pp,ww.local_22c,mm.local_220);
    LoadStringA(DAT_006f7348,0x2201,&DAT_006e8a00,0xff);
    ww.local_230 = &DAT_006e8a00;
    FUN_0044d8a0(DAT_006e932c,pp,ww.local_230,0);
  }
  mm.local_194 = &DAT_005c94e0 + 1;
  for (jj = 0; jj < DAT_005c94e0; jj = jj + 1) {
    mm.local_19c = *mm.local_194;
    mm.local_194 = mm.local_194 + 1;
    ww.local_228 = *mm.local_194;
    mm.local_194 = mm.local_194 + 1;
    LoadStringA(DAT_006f7348,mm.local_19c + 0x134,&DAT_006e8a00,0xff);
    ww.local_234 = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x23a0,&DAT_006dace0,0xff);
    ww.local_238 = &DAT_006dace0;
    sprintf(pp,ww.local_238,ww.local_234,FUN_004087b0(ww.local_228));
    LoadStringA(DAT_006f7348,0x2201,&DAT_006e8a00,0xff);
    ww.local_23c = &DAT_006e8a00;
    FUN_0044d8a0(DAT_006e932c,pp,ww.local_23c,0);
  }
  DAT_005c94e0 = 0;
  DAT_005ca010 = DAT_005c94e0;
}
