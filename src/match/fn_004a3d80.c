// MATCH: exact
// Oracle function at virtual address 0x004a3d80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_0066d108;
extern unsigned int DAT_0067d824;
extern unsigned int DAT_0069c994;
int FUN_004a3e10(void);
int FUN_004a3e80(void);
int FUN_00502670();
int FUN_00506b90(undefined4 param_1,uint param_2,undefined4 *param_3,int param_4);
int FUN_00509ed0(void);

void FUN_004a3d80(void)

{
  struct {
    unsigned char packet[16];
    int timeout;
    int unused;
  } f;

  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0) && (DAT_0069c994 == 0)) {
    DAT_0066d108 = (void *)FUN_004a3e10;
    DAT_0067d824 = SetTimer((HWND)0,0,5000,DAT_0066d108);
    FUN_00509ed0();
    f.timeout = 0x32;
    FUN_00506b90(0xfc,0,f.packet,(void *)FUN_00502670);
  }
  else {
    FUN_004a3e80();
  }
}
