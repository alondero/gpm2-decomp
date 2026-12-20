// MATCH: partial (masked 85.3%, 44 differ)
// Oracle function at virtual address 0x0051b890. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00646670;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c268;
extern char DAT_0071c26c;
int FUN_00403950(char *param_1,undefined4 param_2,int param_3,undefined4 param_4);
int FUN_004039a0();
int FUN_00405530(int param_1,int param_2,int param_3,int param_4,undefined4 param_5);
undefined * FUN_004087b0(int param_1);
int FUN_0047c3e0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9);
int sprintf();

void FUN_0051b890(void)

{
  struct {
    char *slot0;
    char *slot1;
    char *slot2;
    char *slot3;
  } s;
  undefined4 uVar1;
  int local_60;
  char local_44 [60];
  undefined4 local_8;
  
  local_8 = 0;
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x2335,&DAT_006dace0,0xff);
  s.slot0 = &DAT_006dace0;
  FUN_004039a0(s.slot0,0x1e,0x12,9);
  LoadStringA(DAT_006f7348,0x2336,&DAT_006dace0,0xff);
  s.slot1 = &DAT_006dace0;
  uVar1 = FUN_004039a0(s.slot1,0x1e,0x32,9);
  DAT_006dd4f8 = 0xe0;
  uVar1 = FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8),uVar1,0x32,9);
  FUN_004039a0(uVar1);
  FUN_00405530(0x18,0x164,0x212,0x164,10);
  FUN_00405530(0x18,0x55,0x18,0x164,10);
  for (local_60 = 1;
      ((local_60 < 0x53 && ((char)(&DAT_00646670)[DAT_00645d00 * 0x5a + local_60] < '\x1c')) &&
      (local_60 < (int)(uint)*(byte *)(DAT_00645d00 * 0x606 + 0x21 + DAT_00638ba8)));
      local_60 = local_60 + 1) {
    FUN_0047c3e0(local_60 * 7 + 0x18,0x163,4,
                 (0x1b - (char)(&DAT_00646670)[DAT_00645d00 * 0x5a + local_60]) * -8,4,6,0xdc,0xca,
                 0xbc);
    if (((local_60 + -1) / 5) * 5 == local_60 + -1) {
      DAT_006dd4f8 = 0xdc;
      sprintf(local_44,&DAT_0071c268,(char)(&DAT_00646670)[DAT_00645d00 * 0x5a + local_60] + 1);
      FUN_004039a0(local_44,local_60 * 7 + 0x1b,0x6e,0);
      DAT_006dd4f8 = 0xb;
      sprintf(local_44,&DAT_0071c26c,local_60);
      FUN_004039a0(local_44,local_60 * 7 + 0x1b,0x168,0);
    }
  }
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x2337,&DAT_006dace0,0xff);
  s.slot2 = &DAT_006dace0;
  FUN_004039a0(s.slot2,300,0x179,0);
  LoadStringA(DAT_006f7348,0x2338,&DAT_006dace0,0xff);
  s.slot3 = &DAT_006dace0;
  FUN_00403950(s.slot3,0xb,0xaa,0);
}
