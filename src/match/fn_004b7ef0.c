// MATCH: exact
// Oracle function at virtual address 0x004b7ef0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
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

extern unsigned char DAT_005caf70;
extern unsigned char DAT_007197f0;
extern unsigned char DAT_007197f4;
extern unsigned char DAT_007197f8;
extern unsigned char DAT_007197fc;
extern unsigned char DAT_00719800;
extern unsigned char DAT_00719804;
extern unsigned char DAT_00719808;
extern unsigned char DAT_0071980c;
extern unsigned char DAT_00719810;
extern unsigned char DAT_00719814;
extern unsigned char DAT_00719818;
extern unsigned char DAT_0071981c;
extern unsigned char DAT_00719820;
extern unsigned char DAT_00719824;
extern unsigned char DAT_00719828;
extern unsigned char DAT_0071982c;
extern unsigned char DAT_00719830;
extern char s__wav__0071983c[];
extern char s_ceuro_00719834[];
int strcat();
int strcpy();

void FUN_004b7ef0(undefined4 param_1,char param_2)

{
  char local_18 [20];
  
  strcpy(local_18,&DAT_007197f0);
  switch(param_1) {
  case 0:
    strcat(local_18,&DAT_007197f4);
    break;
  case 1:
    strcat(local_18,&DAT_007197f8);
    break;
  case 2:
    strcat(local_18,&DAT_007197fc);
    break;
  case 3:
    strcat(local_18,&DAT_00719800);
    break;
  case 4:
    strcat(local_18,&DAT_00719804);
    break;
  case 5:
    strcat(local_18,&DAT_00719808);
    break;
  case 6:
    strcat(local_18,&DAT_0071980c);
    break;
  case 7:
    strcat(local_18,&DAT_00719810);
    break;
  case 8:
    strcat(local_18,&DAT_00719814);
    break;
  case 9:
    strcat(local_18,&DAT_00719818);
    break;
  case 10:
    strcat(local_18,&DAT_0071981c);
    break;
  case 0xb:
    strcat(local_18,&DAT_00719820);
    break;
  case 0xc:
    strcat(local_18,&DAT_00719824);
    break;
  case 0xd:
    strcat(local_18,&DAT_00719828);
    break;
  case 0xe:
    strcat(local_18,&DAT_0071982c);
    break;
  case 0x14:
    strcat(local_18,&DAT_00719830);
    break;
  default:
    strcat(local_18,s_ceuro_00719834);
    break;
  }
  strcat(local_18,s__wav__0071983c);
  if (param_2 == '\0') {
    strcpy(&DAT_005caf70,local_18);
  }
  else {
    strcat(&DAT_005caf70,local_18);
  }
}
