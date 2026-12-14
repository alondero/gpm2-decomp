// MATCH: exact
// Oracle function at virtual address 0x004e5330. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _strdate _strdate_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef _strdate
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

extern unsigned int DAT_0057b2ee;
extern int DAT_005be7c0;
extern unsigned char DAT_005beb44;
extern unsigned char DAT_005beb46;
extern unsigned char DAT_005beb5a;
extern unsigned char DAT_005beb6e;
extern unsigned char DAT_005beb70;
extern unsigned char DAT_005beb72;
extern unsigned char DAT_005beb74;
extern unsigned char DAT_005beb7e;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f61c;
extern unsigned short DAT_00716120;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004e5490(void);
int FUN_004e5540(undefined2 *param_1);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int _strdate();
int strcpy();

void FUN_004e5330(int param_1)

{
  struct Record {
    unsigned short id;
    char name[20];
    char team[20];
    unsigned short value1;
    unsigned short value2;
    unsigned short value3;
    char date[10];
    unsigned char valid;
  } *record;
  
  FUN_004e5490();
  record = (struct Record *)&DAT_005be7c0 + 15;
  record->id = DAT_00716120;
  strcpy(record->name,&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14);
  strcpy(record->team,(&PTR_s_Flavio_Briatore_0071d168)[(byte)(&DAT_0069eb31)[param_1 * 0xe78]]);
  record->value1 = (ushort)(byte)(&DAT_0069f2a6)[param_1 * 0xe78];
  record->value2 = *(undefined2 *)(&DAT_0069f61c + param_1 * 0xe78);
  record->value3 = (ushort)(byte)(&DAT_0069f2b2)[param_1 * 0xe78];
  record->valid = 1;
  _strdate(record->date);
  if (DAT_0057b2ee != 0) {
    FUN_00506c40(0x69,0,0xfe,0,record,0x3c);
  }
  FUN_004e5540(record);
}
