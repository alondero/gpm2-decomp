// MATCH: exact
// Oracle function at virtual address 0x00448b50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern char DAT_0069c8b0;
extern int DAT_0069c8bc;
extern unsigned char DAT_0069c8cd;
extern char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern short DAT_0069c946;
extern char DAT_0069c948;
extern char DAT_0069c990;
extern char DAT_006dfb10;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00715090;
extern char DAT_00716850;
extern char DAT_00717378;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406770(byte param_1);
int FUN_00406e20(byte param_1);
int FUN_00407420(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_00448da0(void);
int FUN_00449010(void);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);

void FUN_00448b50(int param_1,byte param_2,undefined4 param_3)

{
  struct {
    int loop;
    int dead;
    int y;
    int x;
    int width;
  } frame;

  frame.loop = 0;
  frame.x = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  frame.y = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  frame.width = *(int *)(&DAT_00692f7c + param_1 * 0x40) - frame.x;
  DAT_0069c8cd = '\0';
  if (DAT_006e8ef0 == '\n') {
    frame.x = (&DAT_006e5724)[param_1 * 0x10];
    frame.y = (&DAT_006e5728)[param_1 * 0x10];
    frame.width = (&DAT_006e572c)[param_1 * 0x10] - frame.x;
    if (*(int *)(&DAT_006e5730 + param_1 * 0x40) - (&DAT_006e5728)[param_1 * 0x10] == 0x20) {
      DAT_0069c8cd = '';
    }
    FUN_00406e20(4);
  }
  else if (*(int *)(&DAT_00692f80 + param_1 * 0x40) - *(int *)(&DAT_00692f78 + param_1 * 0x40) ==
           0x20) {
    DAT_0069c8cd = '\x01';
  }
  DAT_0069c990 = param_2;
  DAT_0069c93e = 0xff;
  frame.dead = 0x12f0;
  DAT_0069c948 = 1;
  DAT_0069c8b0 = 0;
  DAT_0069c8bc = param_3;
  if (DAT_0069c8cd == '\x01') {
    FUN_004097f0(0x15,frame.x,frame.y,0x20,0x20,&DAT_006dfb10);
    FUN_0044d6a0(frame.x,frame.y,0x20,0x20);
  }
  FUN_00405b30(&DAT_00717378,0,0,1,FUN_00448da0,FUN_00449010);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_0071508c = DAT_0071508c | 4;
  DAT_0069c944 = (ushort)frame.x;
  if (DAT_0069c8cd == '\x01') {
    DAT_0069c946 = (short)0x1c + frame.y;
    frame.y = frame.y + -4;
  }
  else {
    DAT_0069c946 = (short)(frame.y + 0x14);
    frame.y = frame.y + -0xc;
  }
  for (; frame.loop < (int)(uint)*(ushort *)(&DAT_00716850 + (uint)param_2 * 2);
      frame.loop = frame.loop + 1) {
    FUN_00407420(frame.loop,DAT_0069c944 - 0x10,frame.y,frame.width,0x10);
    frame.y = frame.y + 0x10;
  }
  FUN_00407420(0xffffffff,0,0,0x280,0x1cc);
  FUN_00406770(0);
  DAT_00715090 = (uint)*(ushort *)(&DAT_00716850 + (uint)param_2 * 2);
}
