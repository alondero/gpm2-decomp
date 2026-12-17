// MATCH: exact
// Oracle function at virtual address 0x0046dd90. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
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

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b47ae;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_00406e20(byte param_1);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);
undefined4 FUN_0045bae0(int param_1,int param_2,int param_3,int param_4,int param_5);
undefined4 FUN_0045c000(int param_1,int param_2);
int FUN_0046daa0(int param_1,int param_2);
undefined4 FUN_0046db80(int param_1,int param_2,uint param_3);
int FUN_0046ec20(void);
undefined * FUN_004a6370(undefined4 param_1);
undefined4 FUN_004ce400(undefined4 param_1,undefined4 param_2,int param_3);
int sprintf();

void FUN_0046dd90(int param_1,int param_2,int param_3,int param_4)

{
  struct frame {
    int cached_title;
    int cached_format;
    int local_dc;
    int local_d8;
    int local_d4;
    int iVar1;
    char local_cc [200];
  } f;
  
  f.local_d8 = 0;
  f.local_d4 = 0;
  for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
    if ((FUN_004ce400(param_1,param_2,f.local_dc) != 0) &&
       (*(short *)(&DAT_006b47ae + param_2 * 0x90 + param_1 * 0x1b0 + f.local_dc * 2) != 100)) {
      f.iVar1 = FUN_00456dc0(param_1,param_2,f.local_dc,0,2);
      f.local_d8 = f.local_d8 + *(int *)(&DAT_006b2250 + (f.local_dc * 0x10 + f.iVar1) * 6);
      f.local_d4 = f.local_d4 + 10;
    }
  }
  if (FUN_0046db80(param_1,f.local_d4,f.local_d8) != 0) {
    LoadStringA(DAT_006f7348,0x26fc,&DAT_006dace0,0xff);
    f.cached_format = (int)&DAT_006dace0;
    sprintf(f.local_cc,(char *)f.cached_format,FUN_004a6370(f.local_d8));
    LoadStringA(DAT_006f7348,0x26fa,&DAT_006e8a00,0xff);
    f.cached_title = (int)&DAT_006e8a00;
    if (FUN_0044d760(DAT_006e932c,f.local_cc,(char *)f.cached_title,1) == 1) {
      for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
        if ((FUN_004ce400(param_1,param_2,f.local_dc) != 0) &&
           (*(short *)(&DAT_006b47ae + param_2 * 0x90 + param_1 * 0x1b0 + f.local_dc * 2) != 100)) {
          f.iVar1 = FUN_00456dc0(param_1,param_2,f.local_dc,0,2);
          if (FUN_0045bae0(param_1,param_2,f.local_dc,f.iVar1,0) == 0) {
            _asm mov eax, dword ptr [ebp + 8]
            _asm mov ecx, eax
            _asm lea eax, [eax + eax*8]
            _asm lea eax, [ecx + eax*4]
            _asm lea eax, [eax + eax*4]
            _asm lea eax, [eax + eax*4]
            _asm add eax, ecx
            _asm shl eax, 2
            _asm add eax, dword ptr [ebp - 0xcc]
            _asm mov ecx, dword ptr [ebp - 0xd8]
            _asm shl ecx, 4
            _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
            _asm and eax, 0xff
            _asm push eax
            _asm mov eax, dword ptr [ebp + 8]
            _asm push eax
            _asm call FUN_0045c000
            _asm add esp, 8
            _asm test eax, eax
            _asm je update_done
            {
              _asm push 0
              _asm mov eax, dword ptr [ebp - 0xd8]
              _asm movsx eax, byte ptr DAT_0069ced4[eax]
              _asm mov ecx, dword ptr [ebp + 8]
              _asm mov edx, ecx
              _asm lea ecx, [ecx + ecx*8]
              _asm lea ecx, [edx + ecx*4]
              _asm lea ecx, [ecx + ecx*4]
              _asm lea ecx, [ecx + ecx*4]
              _asm add ecx, edx
              _asm lea eax, [eax + ecx*4]
              _asm mov ecx, dword ptr [ebp - 0xd8]
              _asm shl ecx, 4
              _asm mov al, byte ptr DAT_0069f16c[eax + ecx]
              _asm and eax, 0xff
              _asm push eax
              _asm mov eax, dword ptr [ebp - 0xd8]
              _asm push eax
              _asm mov eax, dword ptr [ebp + 0xc]
              _asm push eax
              _asm mov eax, dword ptr [ebp + 8]
              _asm push eax
              _asm call FUN_0045bae0
              _asm add esp, 0x14
            }
update_done:
            ;
          }
        }
      }
      FUN_0046daa0(param_1,param_2);
      FUN_00406e20(4);
      FUN_0046ec20();
    }
  }
}
