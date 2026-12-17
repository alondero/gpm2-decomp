// MATCH: exact
// Oracle function at virtual address 0x004823f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
extern unsigned int DAT_00651108;
extern unsigned char DAT_00651b80;
extern unsigned int DAT_0066d1a8;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692fac;
int FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_0044ff50(int param_1);
int FUN_004f5890(int param_1);

void FUN_004823f0(undefined4 param_1,int param_2)

{
  struct frame {
    int sprite;
    int index;
  } f;
  
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm jne LAB_00482412
  _asm jmp LAB_0048283b
  _asm jmp LAB_0048242e
LAB_00482412:
  if (DAT_00651108 != 0) {
    DAT_0066d1a8 = 1;
    return;
  }
LAB_0048242e:
  f.index = FUN_0044ff50(0xb);
  _asm cmp dword ptr [ebp - 4], -1
  _asm je NEXT0
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 6
  _asm test byte ptr DAT_00692fac[eax], 1
  _asm jne NEXT0
  f.sprite = 0xd;
  if (FUN_004f5890(3) != 0) {
    f.sprite = f.sprite - 1;
  }
  FUN_004097f0(f.sprite,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
               *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
NEXT0:
  f.index = FUN_0044ff50(10);
  _asm cmp dword ptr [ebp - 4], -1
  _asm je NEXT1
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 6
  _asm test byte ptr DAT_00692fac[eax], 1
  _asm jne NEXT1
  f.sprite = 0xb;
  if (FUN_004f5890(5) != 0) {
    f.sprite = f.sprite - 1;
  }
  FUN_004097f0(f.sprite,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
               *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
NEXT1:
  f.index = FUN_0044ff50(0xc);
  _asm cmp dword ptr [ebp - 4], -1
  _asm je NEXT2
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 6
  _asm test byte ptr DAT_00692fac[eax], 1
  _asm jne NEXT2
  f.sprite = 0xf;
  if (FUN_004f5890(6) != 0) {
    f.sprite = f.sprite - 1;
  }
  FUN_004097f0(f.sprite,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
               *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
NEXT2:
  f.index = FUN_0044ff50(0x1b);
  _asm cmp dword ptr [ebp - 4], -1
  _asm je NEXT3
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 6
  _asm test byte ptr DAT_00692fac[eax], 1
  _asm jne NEXT3
  f.sprite = 0x2f;
  if (FUN_004f5890(1) != 0) {
    f.sprite = f.sprite - 1;
  }
  FUN_004097f0(f.sprite,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
               *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
NEXT3:
  f.index = FUN_0044ff50(0x10);
  _asm cmp dword ptr [ebp - 4], -1
  _asm je NEXT4
  _asm mov eax, dword ptr [ebp - 4]
  _asm shl eax, 6
  _asm test byte ptr DAT_00692fac[eax], 1
  _asm jne NEXT4
  f.sprite = 0x11;
  if ((DAT_0066e508 & 0x10) != 0) {
    f.sprite = f.sprite - 1;
  }
  FUN_004097f0(f.sprite,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
               *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
NEXT4:
  f.index = FUN_0044ff50(0x1d);
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je LAB_00482791
  _asm cmp dword ptr DAT_0057b2e6, 0
  _asm je LAB_00482791
  _asm jmp LAB_0048283b
LAB_00482791:
  _asm cmp dword ptr [ebp - 4], -1
  _asm je LAB_0048283b
  if ((DAT_0066e508 & 0x100) != 0) {
    FUN_004097f0(0x25,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  }
  else {
    FUN_004097f0(0x24,*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c,&DAT_00651b80);
  }
  if (param_2 != 0) {
    FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + f.index * 0x40),
                 *(undefined4 *)(&DAT_00692f78 + f.index * 0x40),0x1e,0x1c);
  }
LAB_0048283b:
  ;
}
