// MATCH: exact
// Oracle function at virtual address 0x0044ad40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f7c;
extern char DAT_00692f80;
extern int DAT_006e5724;
extern int DAT_006e5728;
extern int DAT_006e572c;
extern char DAT_006e5730;
extern char DAT_006e8ef0;
int FUN_0044af20(int param_1,int param_2,int param_3,int param_4,int param_5);

void FUN_0044ad40(int param_1,int param_2,uint param_3)

{
  struct {
    int local_14;
    int local_10;
    int local_c;
    int local_8;
  } f;
  
  if (DAT_006e8ef0 == '\n') {
    f.local_10 = (&DAT_006e5724)[param_1 * 0x10] - 2;
    f.local_14 = (&DAT_006e5728)[param_1 * 0x10] - 2;
    f.local_8 = (&DAT_006e572c)[param_2 * 0x10] - ((&DAT_006e5724)[param_1 * 0x10] + -2);
    f.local_c = *(int *)(&DAT_006e5730 + param_2 * 0x40) - ((&DAT_006e5728)[param_1 * 0x10] + -2);
  }
  else {
    f.local_10 = *(int *)(&DAT_00692f74 + param_1 * 0x40) - 2;
    f.local_14 = *(int *)(&DAT_00692f78 + param_1 * 0x40) - 2;
    f.local_8 = *(int *)(&DAT_00692f7c + param_2 * 0x40) -
              (*(int *)(&DAT_00692f74 + param_1 * 0x40) + -2);
    f.local_c = *(int *)(&DAT_00692f80 + param_2 * 0x40) -
              (*(int *)(&DAT_00692f78 + param_1 * 0x40) + -2);
  }
  if ((param_3 & 2) != 0) {
    param_3 = param_3 & 0xfffffffd;
    if (DAT_006e8ef0 == '\n') {
      _asm mov eax, dword ptr [ebp + 0xc]
      _asm shl eax, 6
      _asm mov eax, dword ptr DAT_006e572c[eax]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm shl ecx, 6
      _asm mov ecx, dword ptr DAT_006e572c[ecx]
      _asm cmp eax, ecx
      _asm jg max_net_x_done
      _asm mov eax, ecx
max_net_x_done:
      _asm mov dword ptr [ebp - 4], eax
      _asm mov eax, dword ptr [ebp + 0xc]
      _asm shl eax, 6
      _asm mov eax, dword ptr DAT_006e5730[eax]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm shl ecx, 6
      _asm mov ecx, dword ptr DAT_006e5730[ecx]
      _asm cmp eax, ecx
      _asm jg max_net_y_done
      _asm mov eax, ecx
max_net_y_done:
      _asm mov dword ptr [ebp - 8], eax
    }
    else {
      _asm mov eax, dword ptr [ebp + 0xc]
      _asm shl eax, 6
      _asm mov eax, dword ptr DAT_00692f7c[eax]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm shl ecx, 6
      _asm mov ecx, dword ptr DAT_00692f7c[ecx]
      _asm cmp eax, ecx
      _asm jg max_off_x_done
      _asm mov eax, ecx
max_off_x_done:
      _asm mov dword ptr [ebp - 4], eax
      _asm mov eax, dword ptr [ebp + 0xc]
      _asm shl eax, 6
      _asm mov eax, dword ptr DAT_00692f80[eax]
      _asm mov ecx, dword ptr [ebp + 8]
      _asm shl ecx, 6
      _asm mov ecx, dword ptr DAT_00692f80[ecx]
      _asm cmp eax, ecx
      _asm jg max_off_y_done
      _asm mov eax, ecx
max_off_y_done:
      _asm mov dword ptr [ebp - 8], eax
    }
    f.local_8 = f.local_8 - f.local_10;
    f.local_c = f.local_c - f.local_14;
  }
  FUN_0044af20(f.local_10,f.local_14,f.local_8,f.local_c,param_3);
}
