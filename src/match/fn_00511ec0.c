// MATCH: exact
// Oracle function at virtual address 0x00511ec0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00645fca;
extern char DAT_0066d3b6;
extern short DAT_0067d9d6;
extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s_weat_d_pcx_0071bef0[];
extern char s_weatpic_d_pcx_0071bee0[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407de0(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4, undefined4 param_5,undefined4 param_6,byte param_7);
int FUN_00411d80(char *param_1,undefined4 param_2);
undefined4 FUN_00411de0(LPCSTR param_1,int param_2,int param_3,int param_4,int param_5,uint param_6);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int sprintf();

void FUN_00511ec0(void)

{
#pragma pack(push, 1)
  struct {
    char *text;
    int y;
    int x;
    int table [25];
    char name [20];
    int selected;
  } f;
#pragma pack(pop)

  
  f.table[0] = 0;
  f.table[1] = 0;
  f.table[2] = 1;
  f.table[3] = 1;
  f.table[4] = 1;
  f.table[5] = 0;
  f.table[6] = 0;
  f.table[7] = 1;
  f.table[8] = 1;
  f.table[9] = 1;
  f.table[10] = 3;
  f.table[0xb] = 3;
  f.table[0xc] = 2;
  f.table[0xd] = 2;
  f.table[0xe] = 2;
  f.table[0xf] = 3;
  f.table[0x10] = 3;
  f.table[0x11] = 2;
  f.table[0x12] = 2;
  f.table[0x13] = 2;
  f.table[0x14] = 3;
  f.table[0x15] = 3;
  f.table[0x16] = 2;
  f.table[0x17] = 2;
  f.table[0x18] = 2;
  DAT_006dd4f8 = 0xb;
  if (DAT_0067d9d6 != 0) {
    sprintf(f.name,s_weatpic_d_pcx_0071bee0,DAT_0066d3b6 + 1);
    f.x = 0x11a;
    f.y = 0xd4;
    FUN_00411de0(f.name,0x115,0x24,0x140,200,0x14);
  }
  else {
    sprintf(f.name,s_weat_d_pcx_0071bef0,DAT_0066d3b6 + 1);
    FUN_00411d80(f.name,0x34);
    f.x = 0xa1;
    f.y = 0x102;
  }
  FUN_00427b70(f.x,f.y,0xa0,0x10,0x19);
  FUN_00407de0(f.x,f.y,f.x + 0xa0,f.y + 0x10,0xb,0xb,0);
  DAT_006dd4f8 = 0xb;
  f.selected = (f.table + ((int)DAT_00645fca + 0))[(int)DAT_0066d3b6 * 5];
  LoadStringA(DAT_006f7348,f.selected + 0x26b6,&DAT_006dace0,0xff);
  f.text = (char *)&DAT_006dace0;
  FUN_004039a0(f.text,f.x + 3,f.y + 1,0);
}
