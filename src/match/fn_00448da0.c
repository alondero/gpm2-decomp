// MATCH: exact
// Oracle function at virtual address 0x00448da0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c990;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e572c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00716850;
extern unsigned char DAT_00716880;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_00409ad0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);

void FUN_00448da0(void)

{
  struct frame {
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    uint height;
    int row;
    uint y;
    uint x;
    int width;
    UINT string_id;
  } f;
  
  f.row = 0;
  f.string_id = *(UINT *)(&DAT_00716880 + (uint)DAT_0069c990 * 4);
  f.x = (uint)DAT_0069c944;
  f.y = (uint)DAT_0069c946;
  f.width = DAT_006e572c - f.x;
  f.height = f.y;
  for (; f.row < (int)(uint)*(ushort *)(&DAT_00716850 + (uint)DAT_0069c990 * 2);
      f.row = f.row + 1) {
    if (DAT_0069c93e == f.row) {
      FUN_00427b70(f.x,f.y,f.width,0x10,0xb);
      DAT_006dd4f8 = 10;
    }
    else {
      FUN_00409ad0(f.x,f.y,f.width,0x10,0x600);
      DAT_006dd4f8 = 0xb;
    }
    if (*(int *)(&DAT_00716880 + (uint)DAT_0069c990 * 4) == 0) {
      FUN_004039a0((&PTR_s_xxxxx_00715fc0)[f.row],f.x + 0x2a,f.y,0);
    }
    else if (DAT_0069c990 == 0xe) {
      LoadStringA(DAT_006f7348,f.string_id,&DAT_006dace0,0xff);
      f.slot0 = &DAT_006dace0;
      FUN_004039a0(f.slot0,f.x + 0x16,f.y,0);
    }
    else if (DAT_0069c990 == 0x14) {
      LoadStringA(DAT_006f7348,f.string_id,&DAT_006dace0,0xff);
      f.slot1 = &DAT_006dace0;
      FUN_004039a0(f.slot1,f.x + 4,f.y,0);
    }
    else if ((DAT_0069c990 >= 0x10) && (DAT_0069c990 <= 0x13)) {
      LoadStringA(DAT_006f7348,f.string_id,&DAT_006dace0,0xff);
      f.slot2 = &DAT_006dace0;
      FUN_004039a0(f.slot2,f.x + 0x16,f.y,0);
    }
    else {
      LoadStringA(DAT_006f7348,f.string_id,&DAT_006dace0,0xff);
      f.slot3 = &DAT_006dace0;
      FUN_004039a0(f.slot3,f.x + 0x2a,f.y,0);
    }
    f.string_id = f.string_id + 1;
    f.y = f.y + 0x10;
  }
  FUN_00407de0(f.x,f.height,(f.width + 0) + f.x,f.y,10,10,0);
}
