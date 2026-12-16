// MATCH: exact
// Oracle function at virtual address 0x0043be40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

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

extern int DAT_0069c994;
extern char DAT_0069f2a8;
extern int DAT_006b7428;
extern int DAT_006b7430;
extern int DAT_006be744;
extern char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_0071508c;
extern short _DAT_00716256;
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_0043bff0(void);
int FUN_0043c260(void);
int FUN_00449fb0(byte param_1);
undefined4 FUN_00511610();
int qsort();

#pragma pack(push,1)
struct sort_entry {
    uint score;
    byte value;
    byte unused;
};
struct frame {
    int ff;
    struct sort_entry entries[13];
    byte unused[6];
    int local_10;
    byte local_c[8];
};
#pragma pack(pop)

void FUN_0043be40(void)

{
  struct frame s;
  
  s.local_10 = 0;
  s.local_c[0] = 2;
  s.local_c[1] = 5;
  s.local_c[2] = 7;
  s.local_c[3] = 10;
  s.local_c[4] = 0xc;
  for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
    s.entries[s.local_10].value = (byte)s.local_10;
    s.entries[s.local_10].score = (uint)(byte)(&DAT_0069f2a8)[s.local_10 * 0xe78];
  }
  qsort(s.entries,0xd,6,FUN_00511610);
  for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
    (&DAT_006b7430)[s.local_10] = (uint)s.entries[s.local_10].value;
  }
  DAT_0069c994 = (&DAT_006b7428)[s.local_c[_DAT_00716256]];
  LoadStringA(DAT_006f7348,0x1ac3,&DAT_006dace0,0xff);
  s.ff = (int)&DAT_006dace0;
  FUN_00405b30(s.ff,0x158,0x186,0,FUN_0043bff0,FUN_0043c260);
  DAT_0071508c = DAT_0071508c | 0x20;
  DAT_006e8eec = 0xf;
  DAT_006be744 = 0x22;
  FUN_00449fb0(2);
  for (s.local_10 = 0; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
    FUN_00406630((&DAT_006b7430)[s.local_10] + 2,0x12,s.local_10 * 0x11 + 0x1e,DAT_006f734c + -0x24,0x10
                );
  }
  FUN_00406770(0);
}
