// MATCH: exact
// Oracle function at virtual address 0x00451410. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned int DAT_00692f64;
extern unsigned int DAT_00692f68;
extern unsigned int DAT_00695f0c;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00717614;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_004082b0(int param_1,int param_2,int param_3,int param_4,byte param_5);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int strcpy();

void FUN_00451410(void)

{
  struct {
    int hidden;
    int width;
    int oldcolor;
    char buffer[100];
  } local_70;
  
  local_70.oldcolor = DAT_006dd4f8;
  LoadStringA(DAT_006f7348,DAT_00695f0c + 0x2580,&DAT_006dace0,0xff);
  local_70.hidden = (int)&DAT_006dace0;
  strcpy(local_70.buffer,local_70.hidden);
  local_70.width = FUN_00407d40(local_70.buffer,0) + 10;
  FUN_004082b0(DAT_00692f64,DAT_00692f68 + 0x14,local_70.width + 2,0x1e,1);
  FUN_00409ad0(DAT_00692f64,DAT_00692f68 + 0x14,local_70.width,0x12,0);
  FUN_00407de0(DAT_00692f64,DAT_00692f68 + 0x14,local_70.width + DAT_00692f64 + -1,DAT_00692f68 + 0x25,10,10,
               0);
  DAT_006dd4f8 = 10;
  FUN_004039a0(local_70.buffer,DAT_00692f64 + 5,DAT_00692f68 + 0x16,0);
  FUN_0044d6a0(DAT_00692f64,DAT_00692f68 + 0x14,local_70.width,0x14);
  DAT_00717614 = 1;
  KillTimer(DAT_006e932c,0xc);
}
