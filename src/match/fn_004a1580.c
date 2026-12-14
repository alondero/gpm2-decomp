// MATCH: exact
// Oracle function at virtual address 0x004a1580. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_0066d26a;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00427b70(int param_1,int param_2,int param_3,int param_4,int param_5);
int sprintf();
int strcpy();

void FUN_004a1580(void)

{
  struct {
    int ss;
    int cc;
    int vv;
    int ii;
    int ff;
    char local_48[68];
  } s;
  
  FUN_00427b70(0x1c,0xb8,0x82,0xc,0x28);
  FUN_00427b70(0xa8,0xb8,0x78,0xc,0x28);
  DAT_006dd4f8 = 10;
  if (!(((DAT_00645d00 + 0) < DAT_0066d26a) &&
       (*(short *)(DAT_00645d00 * 0x606 + 0x4e4 + DAT_00638ba8) != 9999))) {
    LoadStringA(DAT_006f7348,0x1c05,&DAT_006dace0,0xff);
    s.ff = (int)&DAT_006dace0;
    sprintf(s.local_48,s.ff);
  }
  else {
    if (*(short *)(DAT_00645d00 * 0x606 + 0x1a + DAT_00638ba8) < 1) {
      LoadStringA(DAT_006f7348,0x2671,&DAT_006dace0,0xff);
      s.ii = (int)&DAT_006dace0;
      sprintf(s.local_48,s.ii);
    }
    else {
      LoadStringA(DAT_006f7348,0x1c06,&DAT_006dace0,0xff);
      s.vv = (int)&DAT_006dace0;
      sprintf(s.local_48,s.vv,(int)*(short *)(&DAT_00638818 + DAT_00645d00 * 0xe),
              (int)*(short *)(&DAT_0063881a + DAT_00645d00 * 0xe),
              (int)*(short *)(&DAT_0063881c + DAT_00645d00 * 0xe));
    }
  }
  FUN_004039a0(s.local_48,0xab,0xb7,0);
  if (*(short *)(DAT_00645d00 * 0x606 + 0x4f4 + DAT_00638ba8) != 9999) {
    LoadStringA(DAT_006f7348,0x1c07,&DAT_006dace0,0xff);
    s.cc = (int)&DAT_006dace0;
    sprintf(s.local_48,s.cc,(int)*(short *)(DAT_00645d00 * 0x606 + 0x4f4 + DAT_00638ba8),
            (int)*(short *)(DAT_00645d00 * 0x606 + 0x4f6 + DAT_00638ba8),
            (int)*(short *)(DAT_00645d00 * 0x606 + 0x4f8 + DAT_00638ba8));
  }
  else {
    LoadStringA(DAT_006f7348,0x1c08,&DAT_006dace0,0xff);
    s.ss = (int)&DAT_006dace0;
    strcpy(s.local_48,s.ss);
  }
  FUN_004039a0(s.local_48,0x1f,0xb7,0);
}
