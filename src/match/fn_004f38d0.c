// MATCH: partial (masked 93.9%, 22 differ)
// Oracle function at virtual address 0x004f38d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef sprintf
#undef strcat
#undef strchr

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
#define CONCAT22(a, b) (((unsigned int)(unsigned short)(a) << 16) | (short)(b))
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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb3c;
extern unsigned char DAT_0069eb3e;
extern unsigned char DAT_0069eb3f;
extern char DAT_0069eb40;
extern char DAT_0069f968;
extern char DAT_006bec10;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd5c8;
extern char DAT_006dd5fa;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_0071b304;
int FUN_00406e20(int param_1);
undefined4 FUN_00407a50(int param_1,int param_2);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
char *FUN_004a6370(int param_1);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
undefined4 FUN_004f07e0(undefined4 param_1,undefined4 param_2,int param_3);
undefined4 FUN_004f0f30(int param_1,int param_2);
undefined4 FUN_004f1dc0(undefined4 param_1,int param_2,undefined4 param_3);
int FUN_00504890(int param_1,int param_2,int param_3,int param_4);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void FUN_004f38d0(void)

{
  struct {
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
  } s;
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  char *_Dest;
  short iVar4;
  char *_Format;
  undefined1 local_140;
  char local_13c [300];
  int local_10;
  int local_c;
  uint local_8;
  
  local_c = 0;
  iVar1 = atoi(&DAT_006dd5c8);
  local_10 = FUN_004f07e0((int)DAT_006dc7e0,DAT_0069c998,iVar1);
  if (local_10 != 0) {
    if ((&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] != '\x05') {
      local_c = (uint)(byte)(&DAT_0069eb3f)[DAT_0069c994 * 0xe78] *
                *(int *)(&DAT_0069eb40 + DAT_0069c994 * 0xe78);
    }
    local_8 = FUN_004f0f30(DAT_0069c998,iVar1);
    uVar2 = atol(&DAT_006dd5fa);
    LoadStringA(DAT_006f7348,0x270d,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    uVar3 = FUN_004a6370(uVar2);
    sprintf(local_13c,s.slot0,iVar1,uVar3);
    if ((((&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] != '\x05') && (local_c != 0)) &&
       ((&DAT_0069eb3f)[DAT_006dc7e0 * 0xe78] != '\0')) {
      strcat(local_13c,&DAT_0071b304);
      LoadStringA(DAT_006f7348,0x2711,&DAT_006dace0,0xff);
      s.slot1 = &DAT_006dace0;
      uVar3 = FUN_004a6370(local_c,&DAT_006bec10 +
                                   (uint)(byte)(&DAT_0069eb3c)[DAT_0069c994 * 0xe78] * 0x24);
      _Format = s.slot1;
      _Dest = strchr(local_13c,0);
      sprintf(_Dest,_Format,uVar3);
    }
    local_8 = FUN_004f1dc0(local_8,(int)*(short *)(&DAT_0069f968 + DAT_006dc7e0 * 0xe78),100);
    if (uVar2 + 0 >= local_8) {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      s.slot2 = &DAT_006e8a00;
      iVar4 = FUN_0044d760(DAT_006e932c,local_13c,s.slot2,1);
      if (iVar4 == 1) {
        if (local_c != 0) {
          FUN_00407a50((int)DAT_006dc7e0,-local_c);
        }
        local_140 = (undefined1)iVar1;
        (&DAT_0069eb3e)[DAT_006dc7e0 * 0xe78] = local_140;
        (&DAT_0069eb3f)[DAT_006dc7e0 * 0xe78] = (&DAT_0069eb3e)[DAT_006dc7e0 * 0xe78];
        (&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] = (undefined1)DAT_0069c998;
        *(uint *)(&DAT_0069eb40 + DAT_006dc7e0 * 0xe78) = uVar2;
        FUN_004de2e0((int)DAT_006dc7e0,0,0xe,2,(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78],0xffffffff);
        FUN_00504890((int)DAT_006dc7e0,1,DAT_0069c998,iVar1);
        FUN_00406e20(0);
        FUN_0044ead0(0);
      }
    }
    else {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x3aa8,&DAT_006dace0,0xff);
      s.slot3 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,s.slot3,&DAT_006e8a00,0);
    }
  }
  return;
}
