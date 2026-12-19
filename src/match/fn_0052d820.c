// MATCH: partial (masked 86.6%, 103 differ)
// Oracle function at virtual address 0x0052d820. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf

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

extern unsigned int DAT_0054df34;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_00645d02;
extern short DAT_00645fc6;
extern char DAT_0067d9d0;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern char DAT_00690a10;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f9c;
extern int DAT_0069c994;
extern int DAT_006be730;
extern unsigned char DAT_006dace0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
extern char DAT_0071c658;
int FUN_0044d6a0(int a1, int a2, int a3, int a4);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ff50(int param_1);
int FUN_00450010(int param_1);
int FUN_00450270(int param_1,int param_2);
int FUN_00451620(int param_1,int param_2);
int FUN_00480420(void);
int FUN_004875a0(void);
int FUN_00487760(void);
int FUN_004a1eb0(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_0050bf00();
int FUN_00511840(unsigned int param_1,int param_2);
int FUN_00516750(int param_1);
int FUN_0051e1a0(void);
int FUN_00523150(void);
int FUN_00525ac0();
int FUN_0052bcb0();
int FUN_0052c5d0(uint param_1,int param_2);
int FUN_0052e550(int param_1,int param_2,int param_3);
int FUN_0052e910(void);
int FUN_00532820();
int FUN_00532960(int param_1,int param_2,int param_3,int param_4,int param_5);
int atoi();
int sprintf();

void FUN_0052d820(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int local_20;
  int local_1c;
  int local_14;
  uint local_10;
  uint local_c;
  uint local_8;
  
  sVar1 = DAT_00638cf0;
  if (DAT_00717610 < 0) {
    local_8 = 0;
  }
  else {
    if (DAT_006e8ef0 == '\n') {
      local_8 = *(uint *)(&DAT_006e574c + DAT_00715090 * 0x40);
    }
    else {
      local_8 = *(uint *)(&DAT_00692f9c + DAT_00717610 * 0x40);
    }
    local_10 = local_8 & 1;
    if (((int)local_8 >= 40) && ((int)local_8 <= 60)) {
      if ((int)local_8 % 10 < 5) {
        local_10 = 0;
      }
      else {
        local_10 = 1;
      }
    }
    DAT_00645d00 = *(short *)(&DAT_0067d9d0 + local_10 * 2);
    local_20 = (int)DAT_00645d00;
  }
  if (local_20 != -1) {
    switch(local_8) {
    case 10:
    case 0xb:
      if (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
        return;
      }
      if (*(byte *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
        return;
      }
      if (*(short *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) == 0) {
        *(undefined2 *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) = 1;
        FUN_0052e550(0xf,local_20,(int)*(short *)(local_20 * 0x606 + 0x78 + DAT_00638ba8));
      }
      else if (*(short *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) == 1) {
        *(undefined2 *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) = 0;
        FUN_0052e550(0xf,local_20,(int)*(short *)(local_20 * 0x606 + 0x78 + DAT_00638ba8));
      }
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        FUN_00532960(0,(int)DAT_00645d00,5,
                     (int)*(short *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8),0);
      }
      break;
    case 0xc:
    case 0xd:
      DAT_00645d02 = 1;
      FUN_0051e1a0();
      break;
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
      DAT_0069c994 = (int)(local_8 - 0xe) / 2 + 4;
      FUN_00532820();
      break;
    case 0x1e:
      if ((DAT_0057b2ee == 0) && ((FUN_004a1eb0(), DAT_00638cf0 + 0) != sVar1)) {
        FUN_0052bcb0();
      }
      break;
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
      iVar2 = FUN_0044ff50(local_10 * 5 + 0x28);
      if ((int)local_8 < 0x32) {
        iVar3 = atoi(&DAT_00690a10 + DAT_00717610 * 0x32);
        *(char *)(local_8 + local_10 * 5 + DAT_00645d00 * 0x606 + 0x36 + DAT_00638ba8) = (char)iVar3
        ;
      }
      else {
        if (*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
          return;
        }
        if (*(byte *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
          return;
        }
        local_c = 0;
        for (local_1c = 0; local_1c < 4; local_1c = local_1c + 1) {
          if (*(byte *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8) == -1) {
            if ((int)*(short *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8) < (int)(local_c + 10)) {
              *(undefined1 *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8) =
                   *(undefined1 *)(DAT_00645d00 * 0x606 + 0x1e + DAT_00638ba8);
            }
            else {
              *(char *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8) =
                   (byte)local_c + '\n';
            }
            break;
          }
          local_c = (uint)*(byte *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8);
        }
      }
      local_c = FUN_0044ff50(local_10 * 5 + 0x32);
      FUN_00516750((int)*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8));
      local_14 = iVar2;
      for (local_1c = 0; local_1c < 4; local_1c = local_1c + 1) {
        sprintf(&DAT_00690a10 + local_14 * 0x32,&DAT_0071c658,
                (uint)*(byte *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8));
        if (*(byte *)(DAT_00645d00 * 0x606 + local_1c + 0x5e + DAT_00638ba8) == -1) {
          FUN_00450010(local_14);
          FUN_00450270(local_c,0);
          FUN_00451620(local_c,0);
        }
        else {
          FUN_00450010(local_c);
          FUN_00450270(local_14,0);
        }
        local_14 = local_14 + 1;
        local_c = local_c + 1;
      }
      FUN_0044d6a0(*(undefined4 *)(&DAT_00692f74 + iVar2 * 0x40),
                   *(undefined4 *)(&DAT_00692f78 + iVar2 * 0x40),0x87,0x14);
      FUN_004f7d80(0,DAT_006e932c);
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        FUN_00532960(0,(int)DAT_00645d00,0xb,(int)DAT_00645d00,0);
      }
      if (DAT_0067db2b != '\0') {
        FUN_004875a0();
      }
      break;
    case 0x3c:
    case 0x3d:
    case 0x3e:
    case 0x3f:
    case 0x40:
    case 0x41:
    case 0x50:
      iVar2 = (int)(local_8 - 0x3c) / 2;
      sVar1 = *(short *)(DAT_00645d00 * 0x606 + iVar2 * 2 + 0x6e + DAT_00638ba8);
      iVar3 = (DAT_006be730 - *(int *)(&DAT_00692f74 + DAT_00717610 * 0x40)) + -2;
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        FUN_00532960(0,(int)DAT_00645d00,iVar2 + 1,iVar3,0);
      }
      FUN_00511840(iVar2,iVar3);
      if (sVar1 != (iVar3 + 0)) {
        FUN_0052c5d0(1,1);
      }
    }
  }
  switch(local_8) {
  case 1:
    FUN_00532960(0,0,0xe,0,0);
    DAT_0054df34 = 0;
    DAT_0067d9d6 = 0;
    FUN_00480420();
    FUN_004875a0();
    if (DAT_0057b2ee != 0) {
      FUN_00523150();
    }
    break;
  case 2:
    FUN_00487760();
    LoadStringA(DAT_006f7348,0x1bf0,&DAT_006e8a00,0xff);
    LoadStringA(DAT_006f7348,0x1bef,&DAT_006dace0,0xff);
    iVar2 = FUN_0044d760(DAT_006e932c,&DAT_006dace0,&DAT_006e8a00,1);
    if (iVar2 == 1) {
      FUN_0050bf00();
    }
    else {
      FUN_004875a0();
    }
    break;
  case 3:
    FUN_0052e550(0xe,10,1);
    break;
  case 5:
    FUN_0052e910();
    break;
  case 0x1f:
    if (DAT_00645fc6 < 2) {
      LoadStringA(DAT_006f7348,0x2303,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x2302,&DAT_006dace0,0xff);
      FUN_0044d760(DAT_006e932c,&DAT_006dace0,&DAT_006e8a00,0);
    }
    else {
      DAT_0069c994 = 1;
      FUN_00532820();
    }
    break;
  case 0x20:
    if (DAT_00645fc6 < 2) {
      LoadStringA(DAT_006f7348,0x2303,&DAT_006e8a00,0xff);
      LoadStringA(DAT_006f7348,0x2302,&DAT_006dace0,0xff);
      FUN_0044d760(DAT_006e932c,&DAT_006dace0,&DAT_006e8a00,0);
    }
    else {
      DAT_0069c994 = 0;
      FUN_00532820();
    }
    break;
  case 0x21:
    DAT_0069c994 = 9;
    FUN_00532820();
    break;
  case 0x22:
    DAT_00645d02 = 1;
    DAT_0069c994 = 2;
    FUN_00532820();
    break;
  case 0x23:
    DAT_0069c994 = 3;
    FUN_00532820();
    break;
  case 0x24:
    FUN_00525ac0();
    break;
  case 0x25:
    FUN_0052e550(0xb,0xffffffff,0xffffffff);
  }
  if (DAT_00717610 == -2) {
    FUN_00487760();
  }
}
