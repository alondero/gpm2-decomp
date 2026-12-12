// MATCH: exact
// Oracle function at virtual address 0x004e5760. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern unsigned short _DAT_0069f61c;
extern char s_Benetton_0071abe0[];
extern char s_Benetton_0071ac18[];
extern char s_Footwork_0071ac50[];
extern char s_Jase_The_Man_0071ac08[];
extern char s_Martin_O_Neil_0071ac24[];
extern char s_Phil_McDonnell_0071abec[];
extern char s_Phil_McDonnell_0071ac5c[];
extern char s_Speed_Team_0071abfc[];
extern char s_Thomas_Kirky_0071ac40[];
extern char s_Williams_0071ac34[];
int FUN_004e5330(int param_1);
int FUN_004e54c0(void);
int strcpy();


void FUN_004e5760(void)

{
  FUN_004e54c0();
  DAT_0069f2a6 = 8;
  _DAT_0069f61c = 3;
  DAT_0069f2b2 = 0;
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,s_Benetton_0071abe0);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],s_Phil_McDonnell_0071abec);
  FUN_004e5330(0);
  DAT_0069f2a6 = 0xc;
  _DAT_0069f61c = 0;
  DAT_0069f2b2 = 0;
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,s_Speed_Team_0071abfc);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],s_Jase_The_Man_0071ac08);
  FUN_004e5330(0);
  DAT_0069f2a6 = 0xc;
  _DAT_0069f61c = 1;
  DAT_0069f2b2 = 0;
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,s_Benetton_0071ac18);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],s_Martin_O_Neil_0071ac24);
  FUN_004e5330(0);
  DAT_0069f2a6 = 9;
  _DAT_0069f61c = 1;
  DAT_0069f2b2 = 0;
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,s_Williams_0071ac34);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],s_Thomas_Kirky_0071ac40);
  FUN_004e5330(0);
  DAT_0069f2a6 = 10;
  _DAT_0069f61c = 1;
  DAT_0069f2b2 = 0;
  strcpy(&DAT_0069e0f0 + (uint)DAT_0069eb30 * 0x14,s_Footwork_0071ac50);
  strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31],s_Phil_McDonnell_0071ac5c);
  FUN_004e5330(0);
}
