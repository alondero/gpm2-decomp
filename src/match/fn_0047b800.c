// MATCH: partial (masked 87.1%, 27 differ)
// Oracle function at virtual address 0x0047b800. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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

extern unsigned char DAT_0067dc10;
extern unsigned char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern char DAT_0067dc40;
extern int DAT_0069c99c;
extern char DAT_0069d252;
extern char DAT_006b3d28;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_00717f90;
extern char DAT_00717fe8;
extern char DAT_00718040;
extern char DAT_00718098;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_00441770(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_0047a030();
int FUN_0047b0f0(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
int FUN_0047b670(void);
int FUN_0049d850(int p1,int row,int width,int height);
char *FUN_004a6370(int param_1);
int rand();
int sprintf();

void FUN_0047b800(void)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
  } s;
  undefined4 uVar1;
  int iVar2;
  char local_130 [300];
  
  if (DAT_00715090 == 0) {
    LoadStringA(DAT_006f7348,0x1f73,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    uVar1 = FUN_004a6370(*(undefined4 *)(&DAT_0067dc40 + (uint)DAT_0067dc25 * 4),
                         (&DAT_0067dc10)[DAT_0067dc25]);
    sprintf(local_130,s.slot0,uVar1);
    LoadStringA(DAT_006f7348,0x1ef1,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    iVar2 = FUN_0044d760(DAT_006e932c,local_130,s.slot1,4);
    if (iVar2 == 6) {
      FUN_00406e20(0);
      uVar1 = FUN_0044ff50(DAT_0069c99c + 0x14);
      FUN_00450010(uVar1);
      FUN_0047b0f0((&DAT_0067dc30)[DAT_0067dc25],(int)DAT_006dc7e0,DAT_0069c99c,
                   *(undefined4 *)(&DAT_0067dc40 + (uint)DAT_0067dc25 * 4),
                   (&DAT_0067dc10)[DAT_0067dc25]);
      DAT_006b3d28 = 1;
      FUN_0049d850(*(undefined4 *)(&DAT_00717f90 + DAT_0069c99c * 4),
                   *(undefined4 *)(&DAT_00717fe8 + DAT_0069c99c * 4),
                   *(undefined4 *)(&DAT_00718040 + DAT_0069c99c * 4),
                   *(undefined4 *)(&DAT_00718098 + DAT_0069c99c * 4));
      FUN_0047a030();
    }
    else {
      iVar2 = rand();
      if (((iVar2 * 2) / 0x7fff == 0) &&
         (iVar2 = FUN_00441770((int)DAT_006dc7e0), 0 < *(short *)(&DAT_0069d252 + iVar2 * 0x4e))) {
        iVar2 = FUN_00441770((int)DAT_006dc7e0);
        (*(short *)(&DAT_0069d252 + iVar2 * 0x4e))--;
      }
      LoadStringA(DAT_006f7348,0x1ef1,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x1ef4,&DAT_006dace0,0xff);
      s.slot2 = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,s.slot2,&DAT_006e8a00,0);
    }
  }
  else if (DAT_00715090 == 1) {
    FUN_00406e20(0);
  }
  else if (*(byte *)(DAT_00715090 + 0x67dc2e) != 0xff) {
    DAT_0067dc25 = DAT_00715090 - 2;
    FUN_0047b670();
    FUN_00407470();
  }
}
