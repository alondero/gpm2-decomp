// MATCH: exact
// Oracle function at virtual address 0x004ce040. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069ed20;
extern short DAT_006ac454;
extern unsigned char DAT_006b2e32;
undefined4 FUN_0047e350(int param_1,uint param_2);
int FUN_0047e590(int param_1,int param_2,int param_3);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);

void FUN_004ce040(void)

{
  struct {
    int local_14;
    int local_10;
    int local_c;
    int iVar1;
  } s;
  
  for (s.local_14 = 0; s.local_14 < 0xd; s.local_14 = s.local_14 + 1) {
    if ((&DAT_0069eb3b)[s.local_14 * 0xe78] == '\x01') {
      for (s.local_c = 0; s.local_c < 0x1a; s.local_c = s.local_c + 1) {
        if (*(short *)(&DAT_006b2e32 + s.local_c * 0x1a) == DAT_006ac454) {
          if (FUN_0047e350(s.local_14,s.local_c,1) == 1) {
            for (s.local_10 = 0; s.local_10 < 0x16; s.local_10 = s.local_10 + 1) {
              if ((&DAT_0069ed20)[s.local_14 * 0xe78 + s.local_10] == 0xff) {
                s.iVar1 = FUN_0047e590(s.local_14,s.local_c,s.local_10) / 0x14;
                s.iVar1 = s.iVar1 * 1000;
                s.iVar1 = s.iVar1 / 1000;
                if (1000 < s.iVar1) {
                  FUN_004de2e0(s.local_14,0,4,0,s.local_c,s.local_10,s.iVar1,1,0xffffffff);
                  s.local_10 = 0x1e;
                  s.local_c = 0x1a;
                }
              }
            }
          }
        }
      }
    }
  }
}
