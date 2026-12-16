// MATCH: exact
// Oracle function at virtual address 0x0047b280. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_0067dc10;
extern char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern char DAT_0067dc40;
extern int DAT_0069c99c;
extern char DAT_0069eccc;
extern char DAT_006b2e40;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e5738;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_00715088;
extern char DAT_00717ec8;
extern char DAT_00717f90;
extern char DAT_00717fe8;
extern char DAT_00718040;
extern char DAT_00718098;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00405c90(byte param_1);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_0047b670(void);
int FUN_0047b800(void);
undefined4 FUN_0047e350(int param_1,uint param_2);
uint FUN_0047e590(int param_1,int param_2,int param_3);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);

void FUN_0047b280(void)

{
  struct frame {
    int ss;
    int ff;
    unsigned int vv;
    int local_50;
    undefined4 local_4c [16];
    int local_c;
    int local_8;
  } f;
  
  f.local_50 = 0;
  f.local_8 = 0;
  f.local_4c[0] = 0x31;
  f.local_4c[1] = 0x32;
  f.local_4c[2] = 0x33;
  f.local_4c[3] = 0x34;
  f.local_4c[4] = 0x35;
  f.local_4c[5] = 0x36;
  f.local_4c[6] = 0x37;
  f.local_4c[7] = 0x38;
  f.local_4c[8] = 0x71;
  f.local_4c[9] = 0x77;
  f.local_4c[10] = 0x65;
  f.local_4c[0xb] = 0x72;
  f.local_4c[0xc] = 0x74;
  f.local_4c[0xd] = 0x79;
  f.local_4c[0xe] = 0x75;
  f.local_4c[0xf] = 0x69;
  for (f.local_50 = 0; f.local_50 < 10; f.local_50 = f.local_50 + 1) {
    (&DAT_0067dc30)[f.local_50] = 0xff;
  }
  for (f.local_50 = 0; f.local_50 < 0x1a; f.local_50 = f.local_50 + 1) {
    if (FUN_0047e350((int)DAT_006dc7e0,f.local_50,1) == 1) {
      *(undefined4 *)(&DAT_0067dc40 + f.local_8 * 4) =
           FUN_0047e590((int)DAT_006dc7e0,f.local_50,DAT_0069c99c);
      if (*(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + f.local_50 * 0x1a) * 4) == 0) {
        f.local_c = 4;
      }
      else {
        f.local_c = (int)((uint)*(ushort *)(&DAT_0069eccc + DAT_006dc7e0 * 0xe78 + f.local_50 * 2) << 4)
                  / *(int *)(&DAT_00717ec8 + *(short *)(&DAT_006b2e40 + f.local_50 * 0x1a) * 4);
      }
      if (f.local_c < 4) {
        f.local_c = 4;
      }
      else if (0x10 < f.local_c) {
        f.local_c = 0x10;
      }
      f.local_c >>= 1;
      f.local_c <<= 1;
      f.local_c = 0x14 - f.local_c;
      (&DAT_0067dc10)[f.local_8] = (undefined1)f.local_c;
      *(int *)(&DAT_0067dc40 + f.local_8 * 4) = *(int *)(&DAT_0067dc40 + f.local_8 * 4) * f.local_c;
      *(uint *)(&DAT_0067dc40 + f.local_8 * 4) = *(uint *)(&DAT_0067dc40 + f.local_8 * 4) >> 4;
      if (1000 < *(uint *)(&DAT_0067dc40 + f.local_8 * 4)) {
        (&DAT_0067dc30)[f.local_8] = (undefined1)f.local_50;
        f.local_8 = f.local_8 + 1;
        if (f.local_8 == 10) break;
      }
    }
  }
  if (f.local_8 == 0) {
    LoadStringA(DAT_006f7348,0x1ef1,&DAT_006e8a00,0xff);
    f.vv = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x1f72,&DAT_006dace0,0xff);
    f.ff = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,f.ff,f.vv,0);
    FUN_00450010(FUN_0044ff50(DAT_0069c99c));
    FUN_0049d850(*(undefined4 *)(&DAT_00717f90 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00717fe8 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00718040 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00718098 + DAT_0069c99c * 4));
    FUN_0044d6a0(*(undefined4 *)(&DAT_00717f90 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00717fe8 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00718040 + DAT_0069c99c * 4),
                 *(undefined4 *)(&DAT_00718098 + DAT_0069c99c * 4));
  }
  else {
    DAT_0067dc25 = 0;
    LoadStringA(DAT_006f7348,0x18a6,&DAT_006dace0,0xff);
    f.ss = (int)&DAT_006dace0;
    FUN_00405b30(f.ss,0x140,0x180,4,FUN_0047b670,FUN_0047b800);
    FUN_00405c90(2);
    for (f.local_50 = 0; f.local_50 < 10; f.local_50 = f.local_50 + 1) {
      FUN_00406630((&DAT_0067dc30)[f.local_50],0x12,f.local_50 * 0x12 + 0x32,DAT_006f734c + -0x24,0x12);
      *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = f.local_4c[f.local_50];
    }
    FUN_00406770(0);
  }
}
