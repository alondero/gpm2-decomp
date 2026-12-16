// MATCH: exact
// Oracle function at virtual address 0x00452980. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0068040c;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e5728;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e5768;
extern unsigned int DAT_006e8b04;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
extern unsigned int _DAT_006e5730;
extern unsigned int _DAT_006e5770;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_00452ae0(void);
int FUN_00452b70(void);


void FUN_00452980(void)

{
  int jj;

  int mm;
  undefined4 pp [16];
  
  mm = 0;
  pp[0] = 0x31;
  pp[1] = 0x32;
  pp[2] = 0x33;
  pp[3] = 0x34;
  pp[4] = 0x35;
  pp[5] = 0x36;
  pp[6] = 0x37;
  pp[7] = 0x38;
  pp[8] = 0x71;
  pp[9] = 0x77;
  pp[10] = 0x65;
  pp[0xb] = 0x72;
  pp[0xc] = 0x74;
  pp[0xd] = 0x79;
  pp[0xe] = 0x75;
  pp[0xf] = 0x69;
  DAT_0068040c = DAT_006e8b04;
  LoadStringA(DAT_006f7348,0x17a2,&DAT_006dace0,0xff);
  jj = (int)&DAT_006dace0;
  FUN_00405b30(jj,0x140,0x180,0,(void *)FUN_00452ae0,(void *)FUN_00452b70);
  FUN_00405c90(2);
  DAT_006e5768 = DAT_006e5768 + 2;
  _DAT_006e5770 = _DAT_006e5770 + 2;
  DAT_006e5728 = DAT_006e5728 + 2;
  _DAT_006e5730 = _DAT_006e5730 + 2;
  for (mm = 0; mm < 0x10; mm = mm + 1) {
    FUN_00406630(mm,0x12,mm * 0x12 + 0x32,DAT_006f734c + -0x24,0x10);
    *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = pp[mm];
  }
  FUN_00406770(0);
}
