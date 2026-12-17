// MATCH: exact
// Oracle function at virtual address 0x00517190. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0054df40;
extern unsigned int DAT_0058abe0;
extern unsigned int DAT_0061b250;
extern unsigned int DAT_0061b258;
extern unsigned int DAT_00647488;
extern unsigned char DAT_006510d0;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dea0;
extern unsigned short DAT_0066e508;
extern unsigned int DAT_00695f00;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_00715088;
extern unsigned int DAT_0071508c;
extern unsigned char DAT_0071bfc8;
extern char s_tv_set_pcx_0071bfcc[];
int FUN_00405b30(char *param_1,uint param_2,uint param_3,byte param_4,undefined4 param_5, undefined4 param_6);
int FUN_00406630(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5);
int FUN_00406770(byte param_1);
int FUN_0040faa0(undefined4 param_1);
int FUN_00411d80(char *param_1,undefined4 param_2);
int FUN_00487760(void);
int FUN_004b38b0(void);
int FUN_004f5540(void);
int FUN_004f7d80(int param_1,undefined4 param_2);
int FUN_00513da0(void);
undefined4 FUN_00517340(void);
int FUN_00517fd0(void);
int FUN_00518200(void);
int FUN_00518580(void);
undefined4 FUN_00520e50(void);
int FUN_00520e70(void);

void FUN_00517190(void)

{
  struct {
    int dispatch;
    int dead_low;
    int dead_high;
  } f;

  f.dead_low = -1;
  f.dead_high = -1;
  _asm xor eax, eax
  _asm mov ax, word ptr DAT_0066e508
  _asm test al, 8
  _asm jne guard_exit
  _asm call FUN_00520e50
  _asm test eax, eax
  _asm je guard_exit
  _asm movsx eax, word ptr DAT_0066d40a
  _asm test eax, eax
  _asm jne guard_body
guard_exit:
  _asm jmp function_done
guard_body:
  _asm cmp dword ptr DAT_00695f00, offset FUN_00513da0
  _asm je callback_fail
  _asm cmp dword ptr DAT_0058abe0, offset FUN_00513da0
  _asm jne main_body
callback_fail:
  _asm jmp function_done
main_body:
  FUN_00518580();
  FUN_00520e70();
  FUN_00487760();
  DAT_0054df40 = 0;
  FUN_004f5540();
  DAT_006510d0 = DAT_0066dea0;
  DAT_00647488 = 0;
  FUN_00405b30(&DAT_0071bfc8,0,0,1,(void *)FUN_00517fd0,(void *)FUN_00518200);
  DAT_0071508c = DAT_0071508c | 0x20;
  FUN_00406630(0,0,0,0x280,0x1cc);
  *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = 0x400d;
  FUN_00406630(0,0,0,0x280,0x1cc);
  *(undefined4 *)(&DAT_006e5738 + (DAT_00715088 + -1) * 0x40) = 0x4020;
  FUN_004f7d80(0,DAT_006e932c);
  FUN_00406770(0);
  f.dispatch = DAT_006510d0;
  _asm jmp dispatch_test
  _asm jmp function_done
dispatch_body:
  FUN_004b38b0();
  DAT_0061b250 = 0;
  DAT_0061b258 = 0;
  FUN_0040faa0(1);
  FUN_00411d80(s_tv_set_pcx_0071bfcc,0x20);
  if (FUN_00517340() == 0) {
    FUN_00518200();
  }
  _asm jmp function_done
  _asm jmp function_done
dispatch_test:
  _asm cmp dword ptr [ebp - 0xc], 0x14
  _asm je function_done
  _asm jmp dispatch_body
function_done:
  ;
}
