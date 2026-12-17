// MATCH: exact
// Oracle function at virtual address 0x0044fa80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define tolower tolower_hidden
#include <windows.h>
#undef tolower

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

extern char DAT_00692f70;
extern char DAT_00692f74;
extern char DAT_00692f7c;
extern char DAT_00692f88;
extern unsigned char DAT_00692fac;
extern int (*DAT_00695f04)();
extern int (*DAT_00695f08)();
extern int DAT_00695f14;
extern int DAT_00715078;
extern int DAT_0071760c;
extern int DAT_00717610;
undefined4 FUN_00407560(uint param_1,uint param_2);
int FUN_0040a750(void);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0044f460(int param_1,int param_2);
int FUN_00451550(void);
int tolower();

void FUN_0044fa80(void)

{
  int candidate;
  int index;

  index = 0;
  if (((DAT_00715078 == 0x20) || (DAT_00715078 == 0xd)) && (DAT_00695f14 != 0)) {
    FUN_00451550();
    DAT_00717610 = DAT_00695f14;
    FUN_0044eb90(DAT_00717610,0x40);
    goto function_done;
    _asm jmp bottom_scan
  }
  {
    if (DAT_00715078 == 0x70) {
      FUN_0040a750();
    }
    else if (DAT_00715078 == 9) {
      candidate = DAT_00695f14 + 1;
      for (index = 0; index < DAT_0071760c; index = index + 1) {
        if (candidate >= DAT_0071760c) {
          candidate = 1;
        }
        if (*(int *)(&DAT_00692f7c + candidate * 0x40) - *(int *)(&DAT_00692f74 + candidate * 0x40) ==
            0x3c) {
          _asm mov eax, dword ptr [ebp - 4]
          _asm shl eax, 6
          _asm test byte ptr DAT_00692fac[eax], 1
          _asm jne candidate_next
          if (DAT_00695f14 == candidate) {
            DAT_00695f14 = 0;
            FUN_0044f460(candidate,1);
          }
          else {
            FUN_00451550();
            index = DAT_00695f14;
            DAT_00695f14 = candidate;
            FUN_0044f460(index,1);
            FUN_0044f460(DAT_00695f14,1);
            break;
          }
        }
candidate_next:
        candidate = candidate + 1;
      }
    }
bottom_scan:
    _asm cmp dword ptr DAT_00717610, 0x270f
    _asm je scan_start
    _asm mov eax, dword ptr DAT_00717610
    _asm shl eax, 6
    _asm cmp dword ptr DAT_00692f70[eax], 0xa
    _asm je scan_start
    _asm jmp function_done
scan_start:
    {
      for (index = 0; index < DAT_0071760c; index = index + 1) {
        if (FUN_00407560(*(uint *)(&DAT_00692f88 + index * 0x40),DAT_00715078) == 1) {
          _asm mov eax, dword ptr [ebp - 8]
          _asm shl eax, 6
          _asm test byte ptr DAT_00692fac[eax], 1
          _asm jne scan_next
          if (*(int *)(&DAT_00692f70 + index * 0x40) == 4) {
            DAT_00717610 = index;
            (*DAT_00695f04)();
            DAT_00717610 = 9999;
            return;
          }
          DAT_00717610 = index;
          FUN_0044eb90(DAT_00717610,0x40);
          return;
        }
scan_next:
      ;
      }
      DAT_00715078 = tolower(DAT_00715078);
      if (DAT_00695f08 != (code *)0x0) {
        (*DAT_00695f08)();
      }
    }
  }
function_done:
  ;
}
