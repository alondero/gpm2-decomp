// MATCH: exact
// Oracle function at virtual address 0x0051eff0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0054dfb0;
extern unsigned int DAT_0054e134;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00638bb0;
extern unsigned char DAT_00638cb4;
extern unsigned char DAT_00645de0;
extern unsigned char DAT_00651250;
extern unsigned char DAT_00651252;
extern unsigned char DAT_00651254;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
undefined * FUN_004087b0(int param_1);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
int FUN_0051f4e0(int param_1,int param_2);
int FUN_0052e690(undefined4 param_1,int param_2,int param_3);
int FUN_00531b00(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00531b70(undefined1 param_1,undefined4 param_2,undefined4 param_3,char *param_4, char *param_5,undefined1 param_6);
int rand();
int sprintf();

void FUN_0051eff0(void)

{
  struct {
    int cache4;
    int cache3;
    int cache2;
    int cache1;
    int loop;
    int random;
    int flag;
    int counter;
    char text[100];
  } f;
  
  f.flag = false;
  for (f.loop = 0; f.loop < 0x27; f.loop = f.loop + 1) {
    if (*(byte *)(f.loop * 0x606 + 0x514 + DAT_00638ba8) >= 8) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x87) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x82) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x8d) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x85) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x13) continue;
    if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x8e) continue;
    f.random = ((int)(char)(&DAT_006adb34)[*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8) * 0xae] * 0x23 + 0x1a) * rand() / 0x7fff;
    if ((f.random == 0) && (!f.flag)) {
      if (DAT_0066dc37 == '\x05') {
        *(undefined2 *)(f.loop * 0x606 + 6 + DAT_00638ba8) = 0x8f;
        LoadStringA(DAT_006f7348,0x2345,&DAT_006dace0,0xff);
        f.cache1 = (int)&DAT_006dace0;
        sprintf(f.text,f.cache1,FUN_004087b0((int)*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8)));
        *(undefined2 *)(&DAT_00651250 + f.loop * 0xe) =
             *(undefined2 *)(f.loop * 0x606 + 0x22 + DAT_00638ba8);
        *(undefined2 *)(&DAT_00651252 + f.loop * 0xe) =
             *(undefined2 *)(f.loop * 0x606 + 0x24 + DAT_00638ba8);
        *(ushort *)(&DAT_00651254 + f.loop * 0xe) =
             (ushort)*(byte *)(f.loop * 0x606 + 0x21 + DAT_00638ba8);
        FUN_004b4010(0x40,0,1,(int)(char)(&DAT_006adb20)
                                         [*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8) * 0xae]
                     ,0,0,0);
      }
      else if (DAT_0066dc37 == '\x04') {
        DAT_0054dfb0 = 1;
        DAT_0054e134 = f.loop;
        (&DAT_00645de0)[f.loop] = 1;
        *(undefined2 *)(f.loop * 0x606 + 6 + DAT_00638ba8) = 0x13;
        f.counter = 0x82;
        *(undefined2 *)(f.loop * 0x606 + 4 + DAT_00638ba8) = (&DAT_00638bb0)[f.counter];
        f.counter = f.counter + 1;
        FUN_0049d850((int)*(short *)(f.loop * 0x606 + DAT_00638ba8),
                     (int)*(short *)(f.loop * 0x606 + 2 + DAT_00638ba8),8,8);
        FUN_0051f4e0(f.loop,10);
        LoadStringA(DAT_006f7348,0x2346,&DAT_006dace0,0xff);
        f.cache2 = (int)&DAT_006dace0;
        sprintf(f.text,f.cache2,FUN_004087b0((int)*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8)));
      }
      FUN_0052e690(0xc,f.loop,0xffffffff);
      if (DAT_0057b2ee != 0) {
        LoadStringA(DAT_006f7348,0x2347,&DAT_006dace0,0xff);
        f.cache3 = (int)&DAT_006dace0;
        FUN_00531b70(1,0xfb,DAT_006e932c,f.text,f.cache3,0);
      }
      else if (DAT_0066d40a != 0) {
        LoadStringA(DAT_006f7348,0x2347,&DAT_006dace0,0xff);
        f.cache4 = (int)&DAT_006dace0;
        FUN_00531b00(DAT_006e932c,f.text,f.cache4,0);
      }
      f.flag = 1;
                  }
  }
}
