// MATCH: exact
// Oracle function at virtual address 0x00464750. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern int DAT_006b7414;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_00406e20(byte param_1);
int FUN_00407470(void);
int FUN_0040d630(int param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00462e80(void);
int FUN_004641b0(int param_1,int param_2);
undefined4 FUN_00464a80(int param_1,int param_2,int param_3);
int FUN_00464bd0(int param_1,int param_2,int param_3,undefined1 param_4);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
int FUN_00477e50(void);
byte * FUN_004c9950(int param_1,int param_2);
int sprintf();

void FUN_00464750(void)

{
  struct {
    int tail;
    int head;
    char local_cc[200];
  } s;
  
  if (DAT_00715090 == 1) {
    FUN_00406e20(0);
    if (FUN_00475390((int)DAT_006dc7e0,0x16,DAT_006b7414) != 3) {
      FUN_00464a80(DAT_0069c994,(int)DAT_006dc7e0,DAT_0069c99c);
      FUN_00464bd0(DAT_0069c994,(int)DAT_006dc7e0,DAT_0069c99c,1);
      FUN_0040d630(1);
      LoadStringA(DAT_006f7348,0x1f3c,&DAT_006dace0,0xff);
      s.head = (int)&DAT_006dace0;
      sprintf(s.local_cc,s.head,
              &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
              (&PTR_s_Electrical_System_0071d330)[DAT_0069c99c],
              (&PTR_s_Electrical_System_0071d330)[DAT_0069c99c]);
      LoadStringA(DAT_006f7348,0x1ede,&DAT_006e8a00,0xff);
      s.tail = (int)&DAT_006e8a00;
      FUN_0044d760(DAT_006e932c,s.local_cc,s.tail,0);
      if ((int)FUN_004c9950(DAT_0069c994,DAT_0069c99c) >= (int)FUN_004c9950((int)DAT_006dc7e0,DAT_0069c99c)) {
        FUN_004641b0((int)DAT_006dc7e0,DAT_0069c99c);
      }
      FUN_00477e50();
    }
    else {
      FUN_00407470();
    }
  }
  else if (DAT_00715090 == 0) {
    FUN_00406e20(4);
    FUN_00462e80();
  }
}
