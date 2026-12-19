// MATCH: exact
// Oracle function at virtual address 0x004f4190. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb44;
extern char DAT_0069f96c;
extern unsigned char DAT_0069f970;
extern unsigned char DAT_0069f971;
extern char DAT_0069f972;
extern char DAT_006be750;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd500;
extern char DAT_006dd5c8;
extern char DAT_006dd5fa;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_0071b30c;
int FUN_00406e20(int param_1);
undefined4 FUN_00407a50(int param_1,int param_2);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(int a1);
char *FUN_004a6370(int param_1);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
undefined4 FUN_004f09e0(undefined4 param_1,undefined4 param_2,int param_3);
undefined4 FUN_004f1dc0(undefined4 param_1,int param_2,undefined4 param_3);
undefined4 FUN_004f2010(int param_1,int param_2);
int FUN_00504890(int param_1,int param_2,int param_3,int param_4);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void FUN_004f4190(void)

{
#pragma pack(push, 1)
  struct {
    int ccccc;
    int cccc;
    int cc;
    int ss;
    int ff;
    uint uVar3;
    int iVar1;
    char local_138 [300];
    int local_c;
    uint local_8;
  } _f;
#pragma pack(pop)
  
  _f.local_c = 0;
  _f.iVar1 = atoi(&DAT_006dd500 + 0xc8);
  if (FUN_004f09e0((int)DAT_006dc7e0,DAT_0069c998,_f.iVar1) != 0) {
    if ((&DAT_0069eb44)[DAT_0069c994 * 0xe78] != '') {
      _f.local_c = (uint)(byte)(&DAT_0069f971)[DAT_0069c994 * 0xe78] *
                *(int *)(&DAT_0069f972 + DAT_0069c994 * 0xe78);
    }
    _f.local_8 = FUN_004f2010(DAT_0069c998,_f.iVar1);
    _f.uVar3 = atol(&DAT_006dd500 + 0xfa);
    LoadStringA(DAT_006f7348,0x270d,&DAT_006dace0,0xff);
    _f.ff = (int)&DAT_006dace0;
    sprintf(_f.local_138,_f.ff,_f.iVar1,FUN_004a6370(_f.uVar3));
    if ((((&DAT_0069eb44)[DAT_006dc7e0 * 0xe78] != '') && (_f.local_c != 0)) &&
       (0 < (byte)(&DAT_0069f971)[DAT_006dc7e0 * 0xe78])) {
      strcat(_f.local_138,&DAT_0071b30c);
      LoadStringA(DAT_006f7348,0x2711,&DAT_006dace0,0xff);
      _f.ss = (int)&DAT_006dace0;
      sprintf((char *)strchr(_f.local_138,0),_f.ss,FUN_004a6370(_f.local_c),
              (int)(&DAT_006be750 +
                    (uint)(byte)(&DAT_0069eb44)[DAT_0069c994 * 0xe78] * 0x24));
    }
    _f.local_8 = FUN_004f1dc0(_f.local_8,(int)*(short *)(&DAT_0069f96c + DAT_006dc7e0 * 0xe78),100);
    if (0 + _f.uVar3 >= _f.local_8) {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      _f.cc = (int)&DAT_006e8a00;
      if (FUN_0044d760(DAT_006e932c,_f.local_138,_f.cc,1) == 1) {
        if (_f.local_c != 0) {
          FUN_00407a50((int)DAT_006dc7e0,-_f.local_c);
        }
        (&DAT_0069f970)[DAT_006dc7e0 * 0xe78] = (char)_f.iVar1;
        (&DAT_0069f971)[DAT_006dc7e0 * 0xe78] = (&DAT_0069f970)[DAT_006dc7e0 * 0xe78];
        (&DAT_0069eb44)[DAT_006dc7e0 * 0xe78] = (char)DAT_0069c998;
        *(uint *)(&DAT_0069f972 + DAT_006dc7e0 * 0xe78) = _f.uVar3;
        FUN_004de2e0((int)DAT_006dc7e0,0,0xe,5,(&DAT_0069eb44)[DAT_006dc7e0 * 0xe78],0xffffffff);
        FUN_00504890((int)DAT_006dc7e0,3,DAT_0069c998,_f.iVar1);
        FUN_00406e20(0);
        FUN_0044ead0(0);
      }
    }
    else {
      LoadStringA(DAT_006f7348,0x2221,&DAT_006e8a00,0xff);
      _f.cccc = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x3aa8,&DAT_006dace0,0xff);
      _f.ccccc = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,_f.ccccc,_f.cccc,0);
    }
  }
}
