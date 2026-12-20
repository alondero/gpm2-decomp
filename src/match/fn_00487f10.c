// MATCH: partial (masked 82.6%, 129 differ)
// Oracle function at virtual address 0x00487f10. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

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
#define CONCAT24(a, b) ((unsigned int)(b))
#define CONCAT26(a, b) ((unsigned int)(b))
#define CONCAT31(a, b) (((unsigned int)(a) << 8) | (unsigned char)(b))
#define CONCAT44(a, b) ((double)(unsigned int)(b))
#define SUB41(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB42(x, n) ((unsigned short)((unsigned int)(x) >> ((n) * 8)))
#define SUB21(x, n) ((unsigned char)((unsigned int)(x) >> ((n) * 8)))
#define SUB84(x, n) ((unsigned int)(x))
#define SUB82(x, n) ((unsigned short)(x))
#define SUB81(x, n) ((unsigned char)(x))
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

extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00638bb0;
extern unsigned char DAT_00651240;
extern char DAT_006515fa;
extern char DAT_00661137;
extern unsigned char DAT_0066d188;
extern unsigned short DAT_0066d252;
extern unsigned short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069eb3b;
int FUN_004870a0(int car);
int FUN_00514530(int car);
int FUN_0051f690(void);
int FUN_00520720();
int rand();

void FUN_00487f10(void)

{
  char cVar1;
  undefined1 uVar2;
  int uVar3;
  int iVar4;
  int local_1c;
  int local_18;
  int local_10;
  int local_c;
  int local_8;
  
  local_10 = 0;
  for (local_1c = 0; local_1c < 0xd; local_1c = local_1c + 1) {
    (&DAT_006515fa)[local_1c * 0x62] = 0;
  }
  DAT_0066d252 = (ushort)DAT_0066d188;
  for (local_8 = 0; local_8 < 0x1a; local_8 = local_8 + 1) {
    local_1c = 0;
    while ((local_1c < 0x27 &&
           ((*(short *)(local_1c * 0x606 + 0x502 + DAT_00638ba8) != local_8 ||
            (7 < *(byte *)(local_1c * 0x606 + 0x514 + DAT_00638ba8)))))) {
      local_1c = local_1c + 1;
    }
    if ((&local_1c)[0] < 0x27) {
      (&DAT_006515fa)[*(short *)(local_1c * 0x606 + 0x24 + DAT_00638ba8) * 0x62] =
           (&DAT_006515fa)[*(short *)(local_1c * 0x606 + 0x24 + DAT_00638ba8) * 0x62] + '\x01';
      *(undefined2 *)(local_1c * 0x606 + 0x68 + DAT_00638ba8) = 0;
      *(undefined2 *)(local_1c * 0x606 + 4 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + local_10 * 2);
      *(undefined2 *)(local_1c * 0x606 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + (local_10 + 1) * 2);
      *(undefined2 *)(local_1c * 0x606 + 2 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + (local_10 + 2) * 2);
      *(short *)(local_1c * 0x606 + 10 + DAT_00638ba8) =
           *(short *)(&DAT_00638bb0 + (local_10 + 3) * 2) * 2;
      *(undefined2 *)(local_1c * 0x606 + 0x66 + DAT_00638ba8) =
           *(undefined2 *)(&DAT_00638bb0 + (local_10 + 4) * 2);
      *(undefined2 *)(local_1c * 0x606 + 0x62 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x66 + DAT_00638ba8);
      local_10 = local_10 + 5;
      *(undefined2 *)(local_1c * 0x606 + 0x28 + DAT_00638ba8) = 0;
      *(undefined2 *)(local_1c * 0x606 + 0x1a + DAT_00638ba8) = 0;
      *(ushort *)(local_1c * 0x606 + 0x1c + DAT_00638ba8) = DAT_0066d252;
      *(ushort *)(local_1c * 0x606 + 0x1e + DAT_00638ba8) = DAT_0066d252;
      *(short *)(local_1c * 0x606 + 0xc + DAT_00638ba8) = (short)local_8;
      *(undefined2 *)(local_1c * 0x606 + 0x4e8 + DAT_00638ba8) = 0;
      *(undefined2 *)(local_1c * 0x606 + 0x4e6 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4e8 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4e4 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4e6 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4e2 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4e4 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4f0 + DAT_00638ba8) = 0;
      *(undefined2 *)(local_1c * 0x606 + 0x4ee + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4f0 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4ec + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4ee + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4ea + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4ec + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4f8 + DAT_00638ba8) = 9999;
      *(undefined2 *)(local_1c * 0x606 + 0x4f6 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4f8 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4f4 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4f6 + DAT_00638ba8);
      *(undefined2 *)(local_1c * 0x606 + 0x4f2 + DAT_00638ba8) =
           *(undefined2 *)(local_1c * 0x606 + 0x4f4 + DAT_00638ba8);
      if ((&DAT_0069eb3b)[*(short *)(local_1c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] != '\x01') {
        *(undefined1 *)(local_1c * 0x606 + 0x7e + DAT_00638ba8) = 0x14;
        *(undefined1 *)(local_1c * 0x606 + 0x510 + DAT_00638ba8) = 0;
        *(undefined1 *)(local_1c * 0x606 + 0x511 + DAT_00638ba8) = 0;
        *(undefined2 *)(local_1c * 0x606 + 0x80 + DAT_00638ba8) = 0;
        *(undefined2 *)(local_1c * 0x606 + 0x512 + DAT_00638ba8) = 0;
      }
      if (DAT_00661137 == '\0') {
        if (*(char *)(local_1c * 0x606 + 0x7e + DAT_00638ba8) < '\n') {
          *(undefined1 *)(local_1c * 0x606 + 0x7e + DAT_00638ba8) = 0x14;
        }
        *(undefined1 *)(local_1c * 0x606 + 0x510 + DAT_00638ba8) = 0;
        *(undefined1 *)(local_1c * 0x606 + 0x511 + DAT_00638ba8) = 0;
        *(undefined2 *)(local_1c * 0x606 + 0x80 + DAT_00638ba8) = 0;
        *(undefined2 *)(local_1c * 0x606 + 0x512 + DAT_00638ba8) = 0;
      }
      if ((&DAT_0069eb3b)[*(short *)(local_1c * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] != '\x01') {
        FUN_004870a0(local_1c);
      }
      if ((DAT_00661137 == '\0') || (DAT_00651240 == '\x01')) {
        for (local_c = 0; ((*(unsigned char *)((char *)&local_18 + 0)) = DAT_0066d188, local_c + 0) < 4; local_c = local_c + 1) {
          *(undefined1 *)(local_c + local_1c * 0x606 + 0x5e + DAT_00638ba8) = 0xff;
        }
        uVar3 = (uint)DAT_0066d188;
        iVar4 = rand();
        if (((iVar4 * 3) / 0x7fff == 0) && (0x32 < uVar3)) {
          iVar4 = rand();
          cVar1 = (char)((uint)uVar3 >> 2);
          *(char *)(local_1c * 0x606 + 0x5e + DAT_00638ba8) = cVar1 - (char)((iVar4 * 3) / 0x7fff);
          iVar4 = rand();
          *(char *)(local_1c * 0x606 + 0x5f + DAT_00638ba8) =
               cVar1 * '\x02' - (char)((iVar4 * 3) / 0x7fff);
          iVar4 = rand();
          *(char *)(local_1c * 0x606 + 0x60 + DAT_00638ba8) =
               cVar1 * '\x03' - (char)((iVar4 * 3) / 0x7fff);
        }
        else {
          (*(unsigned char *)((char *)&local_18 + 0)) = (char)local_18 / 3;
          *(byte *)(local_1c * 0x606 + 0x5e + DAT_00638ba8) = (byte)local_18;
          iVar4 = rand();
          *(byte *)(local_1c * 0x606 + 0x5f + DAT_00638ba8) =
               (char)local_18 * '\x02' - (char)((iVar4 * 3) / 0x7fff);
        }
        if (*(byte *)(local_1c * 0x606 + 0x26 + DAT_00638ba8) == '\x01') {
          for (local_18 = 0; local_18 < 4; local_18 = local_18 + 1) {
            if (*(byte *)(local_18 + local_1c * 0x606 + 0x5e + DAT_00638ba8) != -1) {
              *(char *)(local_18 + local_1c * 0x606 + 0x5e + DAT_00638ba8) =
                   *(byte *)(local_18 + local_1c * 0x606 + 0x5e + DAT_00638ba8) + -3;
            }
          }
        }
        uVar2 = FUN_00514530(local_1c);
        *(undefined1 *)(local_1c * 0x606 + 0x7e + DAT_00638ba8) = uVar2;
      }
    }
  }
  DAT_0066d26a = 0x27;
  if (DAT_0066dc37 == '\x05') {
    FUN_0051f690();
    FUN_00520720();
  }
  DAT_00661137 = 1;
}
