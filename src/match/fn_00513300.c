// MATCH: exact
// Oracle function at virtual address 0x00513300. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern unsigned int DAT_00718758;
extern unsigned int DAT_0071be78;
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int FUN_005134f0(int param_1,int param_2);
int FUN_005131c0(int param_1,undefined4 param_2,int param_3);
int FUN_00531520(int param_1);

void FUN_00513300(int param_1,undefined4 param_2,undefined4 param_3)

{
  struct {
    undefined4 local_44;
    int local_40;
    uint local_3c;
    undefined4 local_38;
    undefined4 local_34;
    undefined4 local_30;
    undefined4 local_2c;
    undefined4 local_28;
    uint local_24;
    int local_20;
    int local_1c;
    int local_18;
    int local_14;
    uint local_10;
    uint local_c;
    uint local_8;
  } s;
  
  s.local_44 = 2;
  s.local_40 = (int)DAT_0067db2b;
  s.local_3c = (uint)DAT_0066dc37;
  s.local_38 = 0;
  s.local_34 = 0;
  s.local_30 = 0;
  s.local_2c = param_2;
  s.local_28 = param_3;
  s.local_24 = (uint)DAT_0066e508;
  s.local_20 = DAT_00718758;
  s.local_1c = 0;
  s.local_18 = 0;
  s.local_14 = 0;
  s.local_10 = 0;
  s.local_c = 0;
  s.local_8 = 0;
  if (DAT_0057b2ee != 0) {
    FUN_00531520(param_1);
    s.local_38 = FUN_005134f0(param_1,0);
    s.local_34 = FUN_005134f0(param_1,1);
    s.local_30 = FUN_005134f0(param_1,2);
    s.local_1c = (int)*(short *)(param_1 * 0x1212 + 6 + DAT_00638ba8);
    s.local_18 = (int)*(short *)((param_1 * 3 + 1) * 0x606 + 6 + DAT_00638ba8);
    s.local_14 = (int)*(short *)((param_1 * 3 + 2) * 0x606 + 6 + DAT_00638ba8);
    s.local_10 = (uint)*(byte *)(param_1 * 0x1212 + 0x21 + DAT_00638ba8);
    s.local_c = (uint)*(byte *)((param_1 * 3 + 1) * 0x606 + 0x21 + DAT_00638ba8);
    s.local_8 = (uint)*(byte *)((param_1 * 3 + 2) * 0x606 + 0x21 + DAT_00638ba8);
    if ((DAT_00718758 == 0) && (DAT_0071be78 != 0)) {
    }
    else {
      FUN_00506c40(0x1d,0,param_1,0,&s.local_44,0x40);
    }
    goto done;
    FUN_005131c0(param_1,param_2,1);
  }
done:
  ;
}
