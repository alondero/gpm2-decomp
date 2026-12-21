// MATCH: partial (masked 93.2%, 21 differ)
// Oracle function at virtual address 0x00526520. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00007f02;
extern int DAT_0057b2ee;
extern short DAT_00645fe0;
extern unsigned char DAT_0066e4e0;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern char DAT_00692f90;
extern char DAT_00692f94;
extern char DAT_00692f9c;
extern char DAT_006e574c;
extern char DAT_006e8ef0;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044fe20(int param_1,int param_2);
int FUN_00473090(int param_1,int param_2,int param_3,int param_4);
int FUN_00480420(void);
int FUN_004875a0(void);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_00526450(int param_1);
int FUN_005268a0(void);
int FUN_0052bcb0(void);
int FUN_00533b50(void);

void FUN_00526520(void)

{
  int iVar1;

  struct {
    int iVar1;
    int local_14;
    int local_10;
    uint local_c;
    int local_8;
  } s;
  
  if (DAT_00717610 != 0) {
    switch (DAT_00717610) {
    case 1:
      FUN_00533b50();
      if (DAT_0057b2ee != 0) {
        FUN_00506c40(0x3d,0,0xfc,0,(int)&DAT_0066e4e0,0x27);
        FUN_0044fe20(1,1);
        FUN_00509e50(&DAT_00007f02);
      }
      if (DAT_0067d9d6 != 0) {
        FUN_0052bcb0();
      }
      else {
        FUN_00480420();
        if (DAT_0067db2b == '\x01') {
          FUN_004875a0();
        }
      }
      break;
    default:
      if (DAT_006e8ef0 == '\n') {
        s.local_c = *(uint *)(&DAT_006e574c + DAT_00715090 * 0x40);
      }
      else {
        s.local_c = *(uint *)(&DAT_00692f9c + DAT_00717610 * 0x40);
      }
      switch (s.local_c) {
      case 0xfffffffc:
        FUN_005268a0();
        break;
      case 0xfffffffe:
        DAT_00645fe0 = 1;
        FUN_00473090(DAT_00717610,DAT_00717610,1,1);
        FUN_00473090(DAT_00717610 + 1,DAT_00717610 + 1,0,1);
        FUN_0044eb90(DAT_00717610,0);
        FUN_0044eb90(DAT_00717610 + 1,0);
        FUN_00526450(1);
        break;
      case 0xfffffffd:
        DAT_00645fe0 = 0;
        FUN_00473090(DAT_00717610 + -1,DAT_00717610 + -1,0,1);
        FUN_00473090(DAT_00717610,DAT_00717610,1,1);
        FUN_0044eb90(DAT_00717610,0);
        FUN_0044eb90(DAT_00717610 + -1,0);
        FUN_00526450(1);
        break;
      default:
        s.iVar1 = (int)s.local_c / 0xff;
        s.local_8 = s.local_c;
        if ((s.local_c & 0xff) == 3) {
          if (*(int *)(&DAT_00692f94 + DAT_00717610 * 0x40) == 99) {
            s.local_10 = 0xb;
            (&DAT_0066e4e0)[s.iVar1] = 0;
          }
          else {
            s.local_10 = 0xd;
            (&DAT_0066e4e0)[s.iVar1] = 0xff;
          }
          for (s.local_14 = 1; s.local_14 <= 3; s.local_14 = s.local_14 + 1) {
            *(int *)(&DAT_00692f90 + (DAT_00717610 - s.local_14) * 0x40) = s.local_10 + -1;
            *(int *)(&DAT_00692f94 + (DAT_00717610 - s.local_14) * 0x40) = s.local_10;
            FUN_0044eb90(DAT_00717610 - s.local_14,0);
          }
        }
        else {
          (&DAT_0066e4e0)[s.iVar1] = (&DAT_0066e4e0)[s.iVar1] ^ (byte)(1 << (s.local_8 & 0x1f));
        }
        if (s.local_8 == 3) {
          s.local_10 = s.local_10 + 0x56;
        }
        else if (*(int *)(&DAT_00692f94 + DAT_00717610 * 0x40) == 0xb) {
          s.local_10 = 0xd;
        }
        else {
          s.local_10 = 0xb;
        }
        *(int *)(&DAT_00692f90 + DAT_00717610 * 0x40) = s.local_10 + -1;
        *(int *)(&DAT_00692f94 + DAT_00717610 * 0x40) = s.local_10;
        FUN_0044eb90(DAT_00717610,0);
        break;
      }
      break;
    }
  }
}
