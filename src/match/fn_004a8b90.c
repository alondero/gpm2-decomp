// MATCH: exact
// Oracle function at virtual address 0x004a8b90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a1;
int FUN_004417d0(uint param_1,uint param_2);
int FUN_004488d0(void);
int FUN_004a3d80(void);
int FUN_004a8dd0(int param_1,int param_2,uint *param_3);
int FUN_004c3c10(void);
int FUN_004c3c40(undefined1 param_1,byte param_2,undefined1 param_3);
int FUN_004c3d30(void);
int FUN_004c9870(int param_1,int param_2);

void FUN_004a8b90(void)

{
  struct {
    int local_18;
    undefined4 local_14;
    int local_10;
    undefined4 local_c;
    int local_8;
  } s;
  
  s.local_10 = 0;
  s.local_18 = 0;
  s.local_c = 0;
  s.local_8 = 1;
  s.local_14 = 0;
  FUN_004c3c10();
  for (; s.local_10 < 0xd; s.local_10 = s.local_10 + 1) {
    if ((&DAT_0069f2a1)[s.local_10 * 0xe78] == '\0') {
      for (s.local_18 = 0; s.local_18 < 3; s.local_18 = s.local_18 + 1) {
        if (FUN_004a8dd0(s.local_10,s.local_18,&s.local_14) == 0) {
          if (FUN_004417d0(s.local_10,s.local_18) != 0) {
            FUN_004c3c40(10,s.local_10,2,10,s.local_18,s.local_14,0xffffffff);
            if ((&DAT_0069eb3b)[s.local_10 * 0xe78] == '\x01') {
              s.local_8 = 0;
            }
            else {
              FUN_004c9870(s.local_10,s.local_18);
            }
          }
        }
      }
    }
  }
  if (s.local_8 != 0) {
    FUN_004488d0();
    DAT_0069c994 = 0;
    FUN_004a3d80();
  }
  else {
    FUN_004c3d30();
  }
}
