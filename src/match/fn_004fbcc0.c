// MATCH: exact
// Oracle function at virtual address 0x004fbcc0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_00638ba8;
extern short DAT_00651596;
extern short DAT_0066d40a;
extern short DAT_0067d82c;
extern char DAT_00690a10;
extern char DAT_00692fac;
extern char DAT_0069ec0d;
extern char DAT_0069f628;
extern char DAT_0069f62a;
extern char DAT_0069f62c;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713d40;
extern int DAT_0071760c;
extern int DAT_0071b33c;
extern char DAT_0071b628;
extern unsigned char *PTR_s_Electrical_System_0071d330;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044eb90(int param_1,uint param_2);
int FUN_0045c0a0(int param_1);
int FUN_00475390(undefined4 param_1,int param_2,int param_3);
int FUN_004875c0(void);
int FUN_00489aa0(undefined4 param_1,int param_2);
int FUN_00489dd0(undefined4 param_1,int param_2);
int FUN_004f7d80(int param_1,undefined4 param_2);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050c940(int param_1,short param_2);
undefined4 FUN_005115b0(undefined4 param_1,undefined4 param_2,int param_3);
int FUN_005235a0(void);
int atoi();
int sprintf();

void FUN_004fbcc0(void)

{
  struct {
    char *repair_caption;
    char *repair_body;
    char *none_caption;
    char *none_body;
    char *low_body;
    char *low_caption;
    char *high_body;
    char *high_caption;
    int car;
    int i;
    int best_index;
    int durability;
    int best;
    char text[200];
  } f;

  f.car = (int)DAT_006dc7e0;
  f.best = 0x65;
  f.durability = atoi(&DAT_00690a10 + 0x1c2);
  for (f.i = 0; f.i < 0x13; f.i = f.i + 1) {
    if (FUN_005115b0((int)DAT_006dc7e0,DAT_0058a5fc,f.i) != 0) {
      _asm movsx eax, word ptr DAT_006dc7e0
      _asm lea eax, [eax + eax*2]
      _asm lea eax, [eax + eax*8]
      _asm shl eax, 4
      _asm mov ecx, dword ptr [ebp - 0xd8]
      _asm lea eax, [eax + ecx*2]
      _asm mov ecx, dword ptr DAT_0058a5fc
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm movsx eax, word ptr DAT_006b47ae[eax + ecx]
      _asm cmp eax, dword ptr [ebp - 0xcc]
      _asm jge scan_continue
      f.best_index = f.i;
      _asm movsx eax, word ptr DAT_006dc7e0
      _asm lea eax, [eax + eax*2]
      _asm lea eax, [eax + eax*8]
      _asm shl eax, 4
      _asm mov ecx, dword ptr [ebp - 0xd8]
      _asm lea eax, [eax + ecx*2]
      _asm mov ecx, dword ptr DAT_0058a5fc
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm movsx eax, word ptr DAT_006b47ae[eax + ecx]
      _asm mov dword ptr [ebp - 0xcc], eax
    }
scan_continue:
    ;
  }
  if (f.durability > 100) {
    LoadStringA(DAT_006f7348,0x68,&DAT_006e8a00,0xff);
    f.high_caption = &DAT_006e8a00;
    LoadStringA(DAT_006f7348,0x2734,&DAT_006dace0,0xff);
    f.high_body = &DAT_006dace0;
    FUN_0044d760(DAT_006e932c,f.high_body,f.high_caption,0);
    f.durability = 100;
  }
  else {
    if (f.durability < 3) {
      LoadStringA(DAT_006f7348,0x68,&DAT_006e8a00,0xff);
      f.low_caption = &DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2746,&DAT_006dace0,0xff);
      f.low_body = &DAT_006dace0;
      FUN_0044d760(DAT_006e932c,f.low_body,f.low_caption,0);
      f.durability = 3;
    }
    else {
      if (f.best == 0) {
        LoadStringA(DAT_006f7348,0x2736,&DAT_006dace0,0xff);
        f.none_body = &DAT_006dace0;
        sprintf(f.text,f.none_body,(&PTR_s_Electrical_System_0071d330)[f.best_index]);
        LoadStringA(DAT_006f7348,0x68,&DAT_006e8a00,0xff);
        f.none_caption = &DAT_006e8a00;
        FUN_0044d760(DAT_006e932c,f.text,f.none_caption,0);
        return;
      }
      else {
        _asm mov eax, dword ptr [ebp - 0xd0]
        _asm cmp dword ptr [ebp - 0xcc], eax
        _asm jge save_write
        {
          LoadStringA(DAT_006f7348,0x2735,&DAT_006dace0,0xff);
          f.repair_body = &DAT_006dace0;
          sprintf(f.text,f.repair_body,(&PTR_s_Electrical_System_0071d330)[f.best_index],f.durability,
                  f.best);
          LoadStringA(DAT_006f7348,0x68,&DAT_006e8a00,0xff);
          f.repair_caption = &DAT_006e8a00;
          FUN_0044d760(DAT_006e932c,f.text,f.repair_caption,0);
          f.durability = f.best;
        }
      }
    }
  }
save_write:
  sprintf(&DAT_00690a10 + 0x1c2,&DAT_0071b628,f.durability);
  FUN_0044eb90(9,0);
  FUN_00509e50(0x7f02);
  for (f.i = 0; DAT_0071760c > f.i; f.i = f.i + 1) {
    *(uint *)(&DAT_00692fac + f.i * 0x40) = *(uint *)(&DAT_00692fac + f.i * 0x40) | 3;
  }
  FUN_0045c0a0(1);
  if ((*(ushort *)(&DAT_0069f62a + f.car * 0xe78) < 300) &&
     (*(short *)(&DAT_006b47fa + DAT_0058a5fc * 0x90 + DAT_006dc7e0 * 0x1b0) ==
      *(short *)(&DAT_0069f628 + DAT_006dc7e0 * 0xe78))) {
    *(short *)(&DAT_0069f62a + f.car * 0xe78) =
         (short)(*(ushort *)(&DAT_0069f62a + f.car * 0xe78) + f.durability);
  }
  if (*(ushort *)(&DAT_0069f62c + f.car * 0xe78) < 100) {
    *(short *)(&DAT_0069f62c + f.car * 0xe78) =
         (short)(*(ushort *)(&DAT_0069f62c + f.car * 0xe78) + f.durability);
  }
  (&DAT_0069ec0d)[f.car * 0xe78] = (undefined1)f.durability;
  FUN_00475390(f.car,0x15,f.durability * 2000);
  for (f.i = 0; f.i < 0x27; f.i = f.i + 1) {
    *(undefined1 *)(f.i * 0x606 + 0x514 + DAT_00638ba8) = 8;
  }
  FUN_004f7d80(DAT_0071b33c,DAT_00713d40);
  DAT_0066d40a = 0;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x511 + DAT_00638ba8) = 0;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x21 + DAT_00638ba8) = 0;
  *(undefined2 *)(DAT_0058a5f8 * 0x606 + 0x1a + DAT_00638ba8) = 0xffff;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x50d + DAT_00638ba8) = 0;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x514 + DAT_00638ba8) = 0;
  *(undefined2 *)(DAT_0058a5f8 * 0x606 + 0x7a + DAT_00638ba8) = 1;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x7e + DAT_00638ba8) = 5;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x5e + DAT_00638ba8) = 3;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x519 + DAT_00638ba8) = 0x5a;
  *(undefined1 *)(DAT_0058a5f8 * 0x606 + 0x518 + DAT_00638ba8) = 3;
  FUN_005235a0();
  DAT_0067d82c = 0;
  DAT_00651596 = 0;
  FUN_00489aa0(DAT_0058a5fc,(int)DAT_006dc7e0);
  FUN_00489dd0(DAT_0058a5fc,(int)DAT_006dc7e0);
  FUN_0050c940(DAT_0058a5f8,0x14);
  FUN_004875c0();
}
