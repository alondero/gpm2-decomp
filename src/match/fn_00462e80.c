// MATCH: exact
// Oracle function at virtual address 0x00462e80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_00681188;
extern unsigned char DAT_00681194;
extern unsigned char DAT_006909da;
extern unsigned int DAT_00695f00;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f050;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00405f00(undefined4 param_1,char *param_2,uint param_3,int param_4,int param_5,uint param_6 ,int param_7,int param_8,uint param_9);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_00450010(int param_1);
int FUN_004544d0(void);
int FUN_00457870(void);
int FUN_00463140(void);
int FUN_00463a80(void);

void FUN_00462e80(void)

{
  struct {
    int cache3;
    int cache2;
    int cache1;
    int local_4c;
    int local_48;
    undefined4 local_44[16];
  } f;
  
  f.local_48 = 0;
  f.local_44[0] = 0x31;
  f.local_44[1] = 0x32;
  f.local_44[2] = 0x33;
  f.local_44[3] = 0x34;
  f.local_44[4] = 0x35;
  f.local_44[5] = 0x36;
  f.local_44[6] = 0x37;
  f.local_44[7] = 0x38;
  f.local_44[8] = 0x71;
  f.local_44[9] = 0x77;
  f.local_44[10] = 0x65;
  f.local_44[0xb] = 0x72;
  f.local_44[0xc] = 0x74;
  f.local_44[0xd] = 0x79;
  f.local_44[0xe] = 0x75;
  f.local_44[0xf] = 0x69;
  DAT_0069c99c = 0xffffffff;
  if (DAT_00695f00 == FUN_004544d0) {
    DAT_00681188 = 0;
    DAT_00681194 = 8;
  }
  else if (DAT_00695f00 == FUN_00457870) {
    DAT_00681188 = 0xb;
    DAT_00681194 = 8;
  }
  else {
    DAT_00681188 = 0x13;
    DAT_00681194 = 9;
  }
  if (DAT_006909da == '') {
    LoadStringA(DAT_006f7348,0x2431,&DAT_006dace0,0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_00405b30(f.cache1,0x140,0x180,0,FUN_00463140,FUN_00463a80);
  }
  else {
    LoadStringA(DAT_006f7348,0x242c,&DAT_006dace0,0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00405b30(f.cache2,0x140,0x180,0,FUN_00463140,FUN_00463a80);
  }
  DAT_006be744 = DAT_006be744 + -8;
  FUN_00405c90(1);
  LoadStringA(DAT_006f7348,0x12f4,&DAT_006dace0,0xff);
  f.cache3 = (int)&DAT_006dace0;
  FUN_00405f00(0,f.cache3,0,0,2,0x79,1,0,0x5000);
  FUN_00450010(DAT_00715088 + -1);
  f.local_4c = 0;
  for (; f.local_48 < (int)(uint)DAT_00681194; f.local_48 = f.local_48 + 1) {
    if ((((DAT_00681188 != 0x13) || ((&DAT_0069f050)[DAT_0069c994 * 0xe78 + f.local_48] != 0)) &&
        ((uint)DAT_00681188 + f.local_48 != 0x12)) && ((uint)DAT_00681188 + f.local_48 != 0x10)) {
      FUN_00406630((uint)DAT_00681188 + f.local_48,0x10,f.local_4c * 0x12 + 0x32,DAT_006f734c + -0x20,
                   0x12);
      *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = f.local_44[f.local_4c];
      f.local_4c = f.local_4c + 1;
    }
  }
  FUN_00406770(0);
}
