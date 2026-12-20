// MATCH: exact
// Oracle function at virtual address 0x004248d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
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

extern short DAT_00645d02;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069eb31;
extern char DAT_0069eee4;
extern char DAT_0069eef5;
extern int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_00715efc;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_peracc_pcx_00715ef0[];
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00427c40(undefined4 param_1,int param_2,int param_3,undefined1 param_4);
int FUN_004415c0(undefined4 param_1,undefined4 param_2);
char * FUN_00477ad0(char *param_1,char *param_2);
int FUN_004cd6a0();
int sprintf();
int strcat();
int strchr();
int strcpy();

void FUN_004248d0(void)

{
  struct frame {
    char *slot2;
    UINT oldid;
    char *slot1;
    int oldcount;
    char *slot0;
    int count;
    int skill;
    char *rowptr;
    int saved;
    int y;
    int switchval;
    UINT stringid;
    char local_cc [200];
  } f;
  
  f.y = 0x41;
  f.saved = DAT_006e8eec;
  DAT_006e8eec = 0x6e;
  DAT_006be744 = 0x19;
  DAT_006dd4f8 = 0xb;
  FUN_00411d80(s_peracc_pcx_00715ef0,0x34);
  LoadStringA(DAT_006f7348,0x1979,&DAT_006dace0,0xff);
  f.slot0 = &DAT_006dace0;
  strcpy(f.local_cc,f.slot0);
  FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[DAT_006dc7e0 * 0xe78]],
               strchr(f.local_cc,0));
  strcat(f.local_cc,&DAT_00715efc);
  DAT_006dd4f8 = 0xb;
  FUN_004039a0(f.local_cc,DAT_006e8eec + 0x1e,0x32,0);
  f.skill = (byte)(&DAT_0069eee4)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78];
  f.rowptr = &DAT_0069eb30 + (DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78 + 0x3c6;
  f.switchval = (byte)(&DAT_0069eef5)[(DAT_006e9328 + -4) * 0x34 + DAT_006dc7e0 * 0xe78];
  if (DAT_00645d02 == 10) {
    FUN_004cd6a0((int)DAT_006dc7e0,(int)DAT_006e9328,
                 FUN_004415c0((int)DAT_006e9328,(int)DAT_006dc7e0),f.skill);
  }
  switch(f.switchval) {
  case 0:
  case 1:
    f.count = 5;
    f.stringid = 0x36f;
    break;
  case 2:
  case 3:
    f.count = 4;
    f.stringid = 0x368;
    break;
  case 4:
  case 5:
    f.count = 2;
    f.stringid = 0x360;
    break;
  case 6:
  case 7:
    f.count = 3;
    f.stringid = 0x35a;
    break;
  case 8:
  case 9:
    f.count = 4;
    f.stringid = 0x353;
    break;
  }
  DAT_006dd4f8 = 0xb;
  while ((f.oldcount = f.count--) > 0) {
    f.oldid = f.stringid++;
    LoadStringA(DAT_006f7348,f.oldid,&DAT_006dace0,0xff);
    f.slot1 = &DAT_006dace0;
    sprintf(f.local_cc,f.slot1,
            &DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14);
    f.y = f.y + 0x10;
    FUN_004039a0(f.local_cc,DAT_006e8eec + 0x1e,f.y,0);
  }
  f.y = f.y + 0x10;
  f.y = f.y + 0x10;
  LoadStringA(DAT_006f7348,0x197a,&DAT_006dace0,0xff);
  f.slot2 = &DAT_006dace0;
  FUN_004039a0(f.slot2,DAT_006e8eec + 0x1e,f.y,0);
  f.y = f.y + 0x10;
  FUN_00427c40(f.rowptr,0x50,f.y,0xb);
  DAT_006e8eec = f.saved;
}
