// MATCH: exact
// Oracle function at virtual address 0x0043ae60. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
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

extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e210;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069e9d0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1380;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b1fb0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3690;
extern unsigned char DAT_006b3800;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006b6210;
extern unsigned char DAT_006b6350;
extern unsigned char DAT_006b7180;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
char * FUN_00477ad0(char *param_1,char *param_2);
int strcpy();

void FUN_0043ae60(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 <= 0x4e; local_8 = local_8 + 1) {
    strcpy(&DAT_0069e210 + local_8 * 0x15,&DAT_006b1620 + local_8 * 0x15);
    FUN_00477ad0(&DAT_0069e210 + local_8 * 0x15,&DAT_0069e210 + local_8 * 0x15);
  }
  for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
    strcpy(&DAT_006b6350 + local_8 * 0x14,&DAT_006b10e0 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
    strcpy(&DAT_006b1380 + local_8 * 0x14,&DAT_006aceb0 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
    strcpy(&DAT_006b1fb0 + local_8 * 0x14,&DAT_0069dc50 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 <= 0x20; local_8 = local_8 + 1) {
    strcpy(&DAT_006b7180 + local_8 * 0x14,&DAT_006b30e0 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 < 0xe; local_8 = local_8 + 1) {
    strcpy(&DAT_0069e9d0 + local_8 * 0x14,&DAT_0069e0f0 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 < 0x10; local_8 = local_8 + 1) {
    strcpy(&DAT_006b6210 + local_8 * 0x14,&DAT_0069e890 + local_8 * 0x14);
    strcpy(&DAT_006b3800 + local_8 * 0x14,&DAT_006b60d0 + local_8 * 0x14);
  }
  for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
    strcpy(&DAT_006b3690 + local_8 * 0x14,(&PTR_s_Flavio_Briatore_0071d168)[local_8]);
  }
}
