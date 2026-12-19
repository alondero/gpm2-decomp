// MATCH: partial (masked 84.6%, 42 differ)
// Oracle function at virtual address 0x004ad4e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcmp strcmp_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strncmp strncmp_hidden
#include <windows.h>
#undef strcmp
#undef strcpy
#undef strlen
#undef strncmp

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

extern unsigned char DAT_0066dc37;
extern int DAT_0069c998;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned char DAT_00718dd0;
extern char s_GPM__Written_by_Steven_Goodwin___00719118[];
extern char s___gcf_00718ed8[];
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
undefined4 FUN_004adb60(HFILE param_1);
undefined4 FUN_004af1d0(HFILE param_1);
undefined4 FUN_004af9c0(HFILE param_1);
undefined4 FUN_004b05b0(HFILE param_1);
int FUN_004b1810(HFILE param_1);
undefined4 FUN_004b20e0(HFILE param_1);
int strcmp();
int strcpy();
int strlen();
int strncmp();

undefined4 FUN_004ad4e0(LPCSTR param_1,int param_2,int param_3)

{
  HFILE HVar1;
  undefined4 uVar2;
  size_t sVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  char local_ac [2];
  char acStack_aa [62];
  int local_6c;
  char local_68 [100];
  
  pcVar5 = s_GPM__Written_by_Steven_Goodwin___00719118;
  pcVar6 = local_ac;
  for (iVar4 = 0xf; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
    pcVar5 = pcVar5 + 4;
    pcVar6 = pcVar6 + 4;
  }
  *(undefined2 *)pcVar6 = *(undefined2 *)pcVar5;
  pcVar6[2] = pcVar5[2];
  local_6c = 0;
  HVar1 = _lopen(param_1,0x10);
  if (HVar1 == -1) {
    uVar2 = 1;
  }
  else {
    if (param_2 == 8) {
      local_6c = FUN_004af1d0(HVar1);
      if (local_6c == 1) {
        FUN_004af9c0(HVar1);
        _lread(HVar1,local_68,3);
        iVar4 = strncmp(local_68,local_ac,3);
        if (iVar4 == 0) {
          DAT_0066dc37 = '\0';
        }
        _llseek(HVar1,-3,1);
        if (DAT_0066dc37 != '\0') {
          FUN_004b1810(HVar1);
        }
        if (param_3 != 0) {
          strcpy(&DAT_00718dd0,param_1);
        }
      }
    }
    else if (param_2 == 0x10) {
      local_6c = FUN_004adb60(HVar1);
      if ((local_6c != 0) && (param_3 != 0)) {
        strcpy(s___gcf_00718ed8,param_1);
      }
    }
    else if (param_2 == 0x20) {
      local_6c = FUN_004b05b0(HVar1);
    }
    else if ((param_2 == 0x200) && ((local_6c = FUN_004b20e0(HVar1), local_6c + 0) != 0)) {
      strcpy((char *)(DAT_0069c998 * 0x42 + DAT_006dc7e0 * 0xe78 + 0x69f62e),param_1);
    }
    if (local_6c == 0) {
      _lclose(HVar1);
      uVar2 = 2;
    }
    else {
      if ((param_2 != 0x20) && (param_2 != 0x200)) {
        sVar3 = strlen(local_ac);
        _lread(HVar1,local_68,sVar3 + 1);
        iVar4 = strcmp(local_68,local_ac);
        if (iVar4 != 0) {
          LoadStringA(DAT_006f7348,0x17b2,&DAT_006e8a00,0xff);
          LoadStringA(DAT_006f7348,0x17b1,&DAT_006dace0,0xff);
          FUN_0044d760(DAT_006e932c,&DAT_006dace0,&DAT_006e8a00,0);
          _lclose(HVar1);
          return 2;
        }
      }
      HVar1 = _lclose(HVar1);
      if (HVar1 == -1) {
        uVar2 = 2;
      }
      else {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}
