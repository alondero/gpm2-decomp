// MATCH: exact
// Oracle function at virtual address 0x00448940. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern char DAT_00692f9c;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern char DAT_006dfb10;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_006f7348;
extern char DAT_00716880;
extern unsigned char *PTR_s_Brazil_0071e800;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);

void FUN_00448940(int param_1,int param_2)

{
  struct frame {
    int mm;
    int local_20;
    int local_1c;
    int local_18;
    int iVar1;
    int local_10;
    int string_id;
    int local_8;
  } f;
  
  f.local_18 = *(int *)(&DAT_00692f74 + param_1 * 0x40);
  f.local_1c = *(int *)(&DAT_00692f78 + param_1 * 0x40);
  f.local_10 = ((*(int *)(&DAT_00692f7c + param_1 * 0x40) - f.local_18) >> 5) - 3;
  f.local_8 = *(int *)(&DAT_00692f9c + param_1 * 0x40);
  if (DAT_006e8ef0 == '\n') {
    f.local_18 = (&DAT_006e5724)[param_1 * 0x10];
    f.local_1c = (&DAT_006e5728)[param_1 * 0x10];
    f.local_10 = (((&DAT_006e572c)[param_1 * 0x10] - f.local_18) >> 5) - 3;
    f.local_8 = *(int *)(&DAT_006e574c + param_1 * 0x40);
  }
  f.iVar1 = f.local_18;
  FUN_004097f0(0x16,f.local_18,f.local_1c,0x20,0x20,&DAT_006dfb10);
  f.local_18 += 0x20;
  FUN_004097f0(0xc,f.local_18,f.local_1c,0x20,0x20,&DAT_006dfb10);
  for (f.local_20 = 0; f.local_20 < f.local_10; f.local_20 = f.local_20 + 1) {
    f.local_18 += 0x20;
    FUN_004097f0(0xd,f.local_18,f.local_1c,0x20,0x20,&DAT_006dfb10);
  }
  f.local_18 += 0x20;
  FUN_004097f0(0xe,f.local_18,f.local_1c,0x20,0x20,&DAT_006dfb10);
  DAT_006dd4f8 = 0xb;
  f.string_id = *(int *)(&DAT_00716880 + f.local_8 * 4) + param_2;
  if (f.local_8 == 0xf) {
    FUN_004039a0((&PTR_s_Brazil_0071e800)[param_2],f.iVar1 + 0x2a,f.local_1c + 6,0);
  }
  else if (*(int *)(&DAT_00716880 + f.local_8 * 4) == 0) {
    FUN_004039a0((&PTR_s_xxxxx_00715fc0)[param_2],f.iVar1 + 0x2a,f.local_1c + 6,0);
  }
  else {
    LoadStringA(DAT_006f7348,f.string_id,&DAT_006dace0,0xff);
    f.mm = (int)&DAT_006dace0;
    FUN_004039a0(f.mm,f.iVar1 + 0x2a,f.local_1c + 6,0);
  }
}
