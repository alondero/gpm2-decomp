// MATCH: exact
// Oracle function at virtual address 0x00426a70. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_005ca094;
extern char DAT_005ca188;
extern short DAT_00645d02;
extern char DAT_0069ced4;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern char DAT_0069f136;
extern char DAT_006b4794;
extern char DAT_006b47f4;
extern char DAT_006b47f6;
extern int DAT_006b7420;
extern int DAT_006b7584;
extern short DAT_006dc7e0;
extern char DAT_00715f80;
extern int DAT_00717610;
int FUN_00413200(void);
int FUN_00415ee0(void);
int FUN_0041b090(void);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
undefined4 FUN_0045bae0(int param_1,int param_2,int param_3,int param_4,int param_5);
int FUN_004c3df0(void);
byte * FUN_004c9950(int param_1,int param_2);
int FUN_004cf8e0(void);

void FUN_00426a70(void)

{
  int local_10;
  int local_c;
  int local_8;

  if (DAT_00717610 == 0) {
    return;
  }
  switch(DAT_006b7584) {
    case 10:
      if (DAT_00717610 == 2) {
        *(ushort *)
         (&DAT_006b4794 +
         DAT_006dc7e0 * 0x1b0 + *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90) =
             *(ushort *)
              (&DAT_006b4794 +
              DAT_006dc7e0 * 0x1b0 + *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90) &
             ~DAT_0069cefc;
        for (local_10 = 0; local_10 < 0x13; local_10 = local_10 + 1) {
          FUN_0045b630((int)DAT_006dc7e0,*(undefined4 *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c),
                       local_10,0,&local_8);
          if ((byte)(&DAT_00715f80)[local_10] - 1 == local_8) {
            local_8 = FUN_004c9950((int)DAT_006dc7e0,local_10);
          }
          if (*(char *)((int)&DAT_0069ced4 + local_10) < local_8) {
            local_c = FUN_004c9950((int)DAT_006dc7e0,local_10);
            if (*(char *)((int)&DAT_0069ced4 + local_10) < local_c) {
              local_c = (int)*(char *)((int)&DAT_0069ced4 + local_10);
            }
            *(int *)(&DAT_0069f136 + DAT_006dc7e0 * 0xe78) =
                 *(int *)(&DAT_0069f136 + DAT_006dc7e0 * 0xe78) + 10;
            FUN_0045bae0((int)DAT_006dc7e0,
                         *(undefined4 *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c),local_10,local_c
                         ,0);
          }
        }
        if (*(short *)(&DAT_006b47f4 +
                      DAT_006dc7e0 * 0x1b0 +
                      *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90) < DAT_0069cefa) {
          *(short *)(&DAT_006b47f6 +
                    DAT_006dc7e0 * 0x1b0 +
                    *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90) =
               (DAT_0069cefa -
               *(short *)(&DAT_006b47f4 +
                         DAT_006dc7e0 * 0x1b0 +
                         *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90)) +
               *(short *)(&DAT_006b47f6 +
                         DAT_006dc7e0 * 0x1b0 +
                         *(int *)(&DAT_005ca188 + (uint)DAT_005ca094 * 0x2c) * 0x90);
        }
      }
      FUN_004c3df0();
      return;
    case 0x49:
    case 0x4a:
      FUN_00413200();
      return;
    case 0x4c:
      FUN_00413200();
      FUN_00415ee0();
      return;
    }

      if (DAT_00645d02 == 10) {
        FUN_004cf8e0();
      }
      else {
        switch(DAT_006b7420) {
        case 8:
          FUN_00413200();
          break;
        case 10:
          FUN_004c3df0();
          break;
        default:
          FUN_0041b090();
          break;
        }
      }
}
