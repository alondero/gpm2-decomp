// MATCH: exact
// Oracle function at virtual address 0x00504470. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcmp strcmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcmp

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

extern unsigned char DAT_005498d8;
extern unsigned char DAT_0054cb58;
extern unsigned char DAT_0054ccb0;
extern unsigned char DAT_0054ccc4;
extern unsigned char DAT_0054ccc8;
extern unsigned char DAT_0054ccf2;
extern unsigned char DAT_0054ccf4;
extern unsigned int DAT_0054e6c0;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ea;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f02;
extern unsigned int DAT_00589fa8;
extern unsigned char DAT_00589fd8;
extern unsigned char DAT_0069c94c;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006a8a63;
extern unsigned char DAT_006a98db;
extern unsigned char DAT_006aa753;
extern unsigned char DAT_006dd3f0;
extern unsigned char DAT_0071b928;
extern unsigned int DAT_0071c8c4;
extern unsigned int DAT_0071c8cc;
extern unsigned int _DAT_00589fd4;
extern char s__s_SaveGame_Net_0071b92c[];
int FUN_0043c3a0(void);
int FUN_00444910(void);
int FUN_004ac150(int param_1,char *param_2);
int FUN_005068a0(undefined4 param_1,LPCSTR param_2,undefined1 param_3);
int FUN_00507c60(void);
int FUN_005354c0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
int memcpy();
int sprintf();
int strcmp();


void FUN_00504470(int param_1)

{
  #pragma pack(push,1)
  struct frame {
    int local_1b8;
    uint local_1b4;
    undefined1 local_4[2];
    undefined4 local_1ae;
    undefined4 local_1aa;
    undefined4 local_1a6;
    uint local_1a2;
    undefined1 local_19e_pad[2];
    undefined1 local_19c;
    undefined1 local_19b [199];
    int local_d4;
    int local_d0;
    char local_cc [200];
  } f;
  #pragma pack(pop)
  
  f.local_1b4 = 0;
  DAT_0057b2ee = 2;
  DAT_0054e6c0 = 2;
  if (DAT_0071c8c4 != 0) {
    DAT_0054cb58 = 0;
    DAT_005498d8 = DAT_0054cb58;
    f.local_d4 = DAT_0071c8cc + 1;
    DAT_0057b2ea = f.local_d4;
    DAT_0057b2e6 = 0;
    for (f.local_d0 = 0; f.local_d0 < 0xe; f.local_d0 = f.local_d0 + 1) {
      (&DAT_0069eb3b)[f.local_d0 * 0xe78] = 0;
    }
    for (f.local_1b4 = 0; (int)f.local_1b4 < f.local_d4 + 0; f.local_1b4 = f.local_1b4 + 1) {
      f.local_d0 = 0;
      _asm jmp player_scan_test
player_scan_increment:
      _asm inc dword ptr [ebp - 0xcc]
player_scan_test:
      _asm cmp dword ptr [ebp - 0xcc], 0xd
      _asm jge player_scan_done
      strcmp(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[f.local_d0 * 0xe78] * 0x14,
             &DAT_0054ccb0 + f.local_1b4 * 0x46 + 0x18);
      _asm test eax, eax
      _asm jne player_scan_continue
      _asm jmp player_scan_done
player_scan_continue:
      _asm jmp player_scan_increment
player_scan_done:
      ;
      *(short *)(&DAT_00589f02 + f.local_1b4 * 0x22) = (short)f.local_1b4;
      (&DAT_00589f00)[f.local_1b4 * 0x22] = 0;
      (&DAT_0069eb3b)[f.local_d0 * 0xe78] = 1;
      if (f.local_1b4 == 0) {
        (&DAT_0069f98a)[f.local_d0 * 0xe78] = DAT_0069c94c;
      }
      else {
        (&DAT_0069f98a)[f.local_d0 * 0xe78] = (&DAT_0054ccf2)[f.local_1b4 * 0x46];
      }
      FUN_00444910();
    }
    for (f.local_1b8 = 1; f.local_1b8 < 4; f.local_1b8 = f.local_1b8 + 1) {
      if (*(int *)((int)&DAT_0054ccc4 + f.local_1b8 * 0x46) != 0) {
        (&DAT_0069f98a)[*(short *)(&DAT_0054ccf4 + f.local_1b8 * 0x46) * 0xe78] =
             (&DAT_0054ccf2)[f.local_1b8 * 0x46];
      }
    }
    DAT_006aa753 = 2;
    DAT_006a98db = 2;
    DAT_006a8a63 = 2;
    DAT_00589f00 = 1;
    f.local_1b4 = 1;
    _asm jmp send_test
send_increment:
    _asm inc dword ptr [ebp - 0x1b0]
send_test:
    _asm mov eax, dword ptr [ebp - 0x1b0]
    _asm cmp dword ptr [ebp - 0xd0], eax
    _asm jle send_done
    {
      f.local_4[0] = 0x1f;
      f.local_4[1] = 0;
      f.local_1ae = 0x16;
      f.local_1aa = 0;
      f.local_1a6 = 0;
      f.local_1a2 = f.local_d4 << 8 | f.local_1b4;
      f.local_19c = (undefined1)f.local_1b4;
      memcpy(f.local_19b,&f.local_4[0],0x12);
      FUN_005354c0(f.local_1b4,&f.local_19c,0x13);
      _asm jmp send_increment
    }
send_done:
    ;
    FUN_0043c3a0();
    if (param_1 == 2) {
      FUN_004ac150(8,&DAT_0071b928);
    }
    DAT_00589fa8 = 1;
    DAT_00589fd8 = 0;
    _DAT_00589fd4 = 1;
    sprintf(f.local_cc,s__s_SaveGame_Net_0071b92c,&DAT_006dd3f0);
    FUN_004ac150(1,f.local_cc);
    FUN_005068a0(0xfb,f.local_cc,0x62);
    FUN_00507c60();
    DAT_00589fa8 = 0;
  }
}
