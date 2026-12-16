// MATCH: exact
// Oracle function at virtual address 0x00442300. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern short DAT_00645d02;
extern char DAT_006b6604;
extern char DAT_006b9560;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00403d00(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004428c0(undefined4 param_1);
undefined4 FUN_00442a60(int param_1,uint param_2);
int FUN_0044af20(int param_1,int param_2,int param_3,int param_4,int param_5);
char * FUN_00477ad0(char *param_1,char *param_2);

void FUN_00442300(void)

{
  struct frame {
    char *slots[18];
    int counter;
    int y;
    int x;
    int width;
    char text[20];
    int right;
  } f;
  
  f.right = 0x1d4;
  FUN_0040bd30(0x13);
  FUN_0044af20(0x1cc,0x32,0x98,0x14a,0);
  for (f.counter = 0; f.counter < 0x14; f.counter = f.counter + 1) {
    DAT_006dd4f8 = 0xb;
    f.x = (f.counter % 5) * 0x51 + 0x21;
    f.y = (f.counter / 5 & 3U) * 100 + 0x32;
    FUN_00477ad0((&PTR_s_Brazil_0071e800)[*(short *)(&DAT_006b6604 + f.counter * 0x94)],f.text);
    FUN_00403d00(f.text,f.x + 0x22,f.y + 0x46,0);
    if (DAT_00645d02 == 7) {
      if (FUN_00442a60((int)DAT_006dc7e0,f.counter) == 0) {
        FUN_004091c0(0,f.x + 0xc,f.y + 0xe,0x28,0x24,&DAT_006b9560);
      }
    }
  }
  if (DAT_00645d02 == 0) {
    f.y = 0x28;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x1220,&DAT_006dace0,0xff);
    f.slots[17] = &DAT_006dace0;
    f.width = FUN_004039a0(f.slots[17],0x21,0x1b,4);
    LoadStringA(DAT_006f7348,0x1221,&DAT_006dace0,0xff);
    f.slots[16] = &DAT_006dace0;
    FUN_004039a0(f.slots[16],f.width + 4,0x1b,4);
    f.y = 0x46;
    LoadStringA(DAT_006f7348,0x3b0c,&DAT_006dace0,0xff);
    f.slots[15] = &DAT_006dace0;
    FUN_004039a0(f.slots[15],f.right,f.y,4);
    f.y = f.y + 0x10;
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1222,&DAT_006dace0,0xff);
    f.slots[14] = &DAT_006dace0;
    FUN_004039a0(f.slots[14],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1223,&DAT_006dace0,0xff);
    f.slots[13] = &DAT_006dace0;
    FUN_004039a0(f.slots[13],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1224,&DAT_006dace0,0xff);
    f.slots[12] = &DAT_006dace0;
    FUN_004039a0(f.slots[12],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x3b00,&DAT_006dace0,0xff);
    f.slots[11] = &DAT_006dace0;
    FUN_004039a0(f.slots[11],f.right,f.y,0);
    f.y = f.y + 0x10;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1227,&DAT_006dace0,0xff);
    f.slots[10] = &DAT_006dace0;
    FUN_004039a0(f.slots[10],f.right,f.y,0);
    f.y = f.y + 0x10;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1225,&DAT_006dace0,0xff);
    f.slots[9] = &DAT_006dace0;
    FUN_004039a0(f.slots[9],f.right,f.y,0);
    f.y = f.y + 0x10;
    LoadStringA(DAT_006f7348,0x1226,&DAT_006dace0,0xff);
    f.slots[8] = &DAT_006dace0;
    FUN_004039a0(f.slots[8],f.right + 0x14,f.y,0);
  }
  else {
    f.y = 0x26;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x1d88,&DAT_006dace0,0xff);
    f.slots[7] = &DAT_006dace0;
    FUN_004039a0(f.slots[7],0x21,0x1b,4);
    f.y = 0x46;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x3b0c,&DAT_006dace0,0xff);
    f.slots[6] = &DAT_006dace0;
    FUN_004039a0(f.slots[6],f.right,f.y,4);
    f.y = f.y + 0x10;
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1d89,&DAT_006dace0,0xff);
    f.slots[5] = &DAT_006dace0;
    FUN_004039a0(f.slots[5],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1223,&DAT_006dace0,0xff);
    f.slots[4] = &DAT_006dace0;
    FUN_004039a0(f.slots[4],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1224,&DAT_006dace0,0xff);
    f.slots[3] = &DAT_006dace0;
    FUN_004039a0(f.slots[3],f.right,f.y,0);
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x3b00,&DAT_006dace0,0xff);
    f.slots[2] = &DAT_006dace0;
    FUN_004039a0(f.slots[2],f.right,f.y,0);
    f.y = f.y + 0x10;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1227,&DAT_006dace0,0xff);
    f.slots[1] = &DAT_006dace0;
    FUN_004039a0(f.slots[1],f.right,f.y,0);
    f.y = f.y + 0x10;
    f.y = f.y + 0x20;
    LoadStringA(DAT_006f7348,0x1d8a,&DAT_006dace0,0xff);
    f.slots[0] = &DAT_006dace0;
    FUN_004039a0(f.slots[0],f.right,f.y,0);
  }
  FUN_004428c0(0);
}
