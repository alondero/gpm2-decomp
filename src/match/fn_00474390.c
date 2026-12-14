// MATCH: exact
// Oracle function at virtual address 0x00474390. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atol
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
extern char DAT_0069f4e0;
extern char DAT_0069f4e4;
extern char DAT_0069f4e8;
extern char DAT_0069f4ec;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern char DAT_006b3d28;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd500;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406770(byte param_1);
int FUN_00406e20(byte param_1);
int FUN_0040d630(int param_1);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00473450(void);
int FUN_00473900(char param_1);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
int FUN_00475610(void);
char *FUN_004a6370(int param_1);
char *FUN_004a63b0(int param_1);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);
int atol();
int sprintf();

void FUN_00474390(void)

{

  struct {
    int c124;
    int c120;
    int c11c;
    int c118;
    int c114;
    int c110;
    int c10c;
    int c108;
    int c104;
    int c100;
    int cfc;
    int cf8;
    int cf4;
    int cf0;
    int cec;
    int ce8;
    int ce4;
    int ce0;
    int cdc;
    int avail;
    unsigned short result;
    unsigned short result_pad;
    char local_d4[200];
    int local_c;
    uint local_8;
  } s;
  
  s.local_8 = atol((char *)&DAT_006dd500 + 0x64);
  if (DAT_00715090 < 2) {
    if (DAT_00715090 == 1) {
      if (DAT_0069c994 == 0) {
        if (s.local_8 == 0) {
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          s.cdc = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x2263,&DAT_006dace0,0xff);
          s.ce0 = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,(char *)s.ce0,(char *)s.cdc,0);
          return;
        }
        if ((0 < (int)(*(uint *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) - s.local_8)) &&
           ((int)(*(uint *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) - s.local_8) < 1000)) {
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          s.ce4 = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x2398,&DAT_006dace0,0xff);
          s.ce8 = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,(char *)s.ce8,(char *)s.ce4,0);
          return;
        }
        DAT_006b3d28 = 1;
        if (*(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78) < s.local_8) {
          s.local_8 = *(uint *)(&DAT_0069f4ec + DAT_006dc7e0 * 0xe78);
        }
        if (*(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) < s.local_8) {
          s.local_8 = *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
        }
        if (*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78) < (int)s.local_8) {
          s.local_8 = *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
        }
        s.local_c = *(undefined4 *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78);
        *(uint *)(&DAT_0069f4e8 + DAT_006dc7e0 * 0xe78) = s.local_8;
        *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) =
             *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) - s.local_8;
        FUN_00473900(1);
        if (0 < *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)) {
          LoadStringA(DAT_006f7348,0x2266,&DAT_006dace0,0xff);
          s.cec = (int)&DAT_006dace0;
          sprintf(s.local_d4,(char *)s.cec,FUN_004a6370(*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)),
                  *(int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78),
                  FUN_004a63b0(*(int *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78)));
        }
        else {
          LoadStringA(DAT_006f7348,0x2265,&DAT_006dace0,0xff);
          s.cf0 = (int)&DAT_006dace0;
          sprintf(s.local_d4,(char *)s.cf0,FUN_004a6370(s.local_c));
        }
        LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
        s.cf4 = (int)&DAT_006e8a00;
        s.result = FUN_0044d760(DAT_006e932c,s.local_d4,(char *)s.cf4,4);
        if (s.result == 7) {
          FUN_00406e20(0);
          *(uint *)(&DAT_0069f4e4 + DAT_006dc7e0 * 0xe78) = s.local_8;
          *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) =
               *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) + s.local_8;
          FUN_00473900(0);
          return;
        }
        FUN_00406e20(0);
        FUN_00475390((int)DAT_006dc7e0,0x19,s.local_8);
        FUN_0044ead0(0);
        LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
        s.cf8 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x2267,&DAT_006dace0,0xff);
        s.cfc = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c,(char *)s.cfc,(char *)s.cf8,0);
        FUN_004de2e0((int)DAT_006dc7e0,0,5,0x15,
                     *(undefined4 *)(&DAT_0069f4e8 + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78),0xffffffff);
      }
      else {
        s.avail = FUN_00475610();
        if (s.local_8 == 0) {
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          s.c100 = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x2268,&DAT_006dace0,0xff);
          s.c104 = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,(char *)s.c104,(char *)s.c100,0);
          return;
        }
        if ((int)s.local_8 % 1000 != 0) {
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          s.c108 = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x2269,&DAT_006dace0,0xff);
          s.c10c = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,(char *)s.c10c,(char *)s.c108,0);
          return;
        }
        if (s.avail < s.local_8) {
          s.local_8 = s.avail;
          LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
          s.c110 = (int)&DAT_006e8a00;
          LoadStringA(DAT_006f7348,0x226a,&DAT_006dace0,0xff);
          s.c114 = (int)&DAT_006dace0;
          FUN_0044d760(DAT_006e932c,(char *)s.c114,(char *)s.c110,0);
          FUN_00406770(0);
          return;
        }
        DAT_006b3d28 = 1;
        *(uint *)(&DAT_0069f4e4 + DAT_006dc7e0 * 0xe78) = s.local_8;
        *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) =
             *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) + s.local_8;
        FUN_00473900(0);
        LoadStringA(DAT_006f7348,0x226b,&DAT_006dace0,0xff);
        s.c118 = (int)&DAT_006dace0;
        sprintf(s.local_d4,(char *)s.c118,FUN_004a6370(*(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78)),
                *(int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78),
                FUN_004a63b0(*(int *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78)));
        LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
        s.c11c = (int)&DAT_006e8a00;
        s.result = FUN_0044d760(DAT_006e932c,s.local_d4,(char *)s.c11c,4);
        if (s.result == 7) {
          *(uint *)(&DAT_0069f4e8 + DAT_006dc7e0 * 0xe78) = s.local_8;
          *(uint *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) =
               *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) - s.local_8;
          FUN_00473900(1);
          return;
        }
        FUN_00406e20(0);
        FUN_00475390((int)DAT_006dc7e0,6,s.local_8);
        FUN_0044ead0(0);
        LoadStringA(DAT_006f7348,0x2264,&DAT_006e8a00,0xff);
        s.c120 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x2267,&DAT_006dace0,0xff);
        s.c124 = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c,(char *)s.c124,(char *)s.c120,0);
        FUN_004de2e0((int)DAT_006dc7e0,0,5,0x14,
                     *(undefined4 *)(&DAT_0069f4e4 + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78),
                     *(undefined4 *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78),0xffffffff);
      }
      FUN_00473450();
      FUN_0044d6a0(0x14,0x14,0xf0,0xf9);
      FUN_0040d630(1);
    }
    else {
      FUN_00406e20(0);
    }
  }
}
