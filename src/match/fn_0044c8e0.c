// MATCH: exact
// Oracle function at virtual address 0x0044c8e0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
typedef int INT_PTR;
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

extern unsigned char DAT_00000067;
extern unsigned int DAT_0057b2c0;
extern unsigned int DAT_0057b2c4;
extern unsigned char DAT_00589fd8;
extern unsigned char DAT_006dd3f0;
extern unsigned char DAT_007174a8;
extern unsigned int _DAT_00589fd4;
extern char s__s_SaveGame_Net_007174ac[];
extern char s_sending_FILE_007174e0[];
extern char s_sending_SM_MSG_LOADED_GAME_START_007174bc[];
int FUN_00402aa0(void);
int show_main_page(void);
undefined4 FUN_0044ca00();
int FUN_004ac150(int param_1,char *param_2);
int FUN_005068a0(undefined4 param_1,LPCSTR param_2,undefined1 param_3);
undefined4 send_packet(int param_1,int param_2,int param_3,uint param_4);
int FUN_00507c60(void);
int FUN_00509b10(void);
int sprintf();


void FUN_0044c8e0(void)

{
  INT_PTR local_d4;
  code *local_d0;
  char local_cc [200];
  
  FUN_00402aa0();
  local_d0 = (void *)FUN_0044ca00;
  local_d4 = DialogBoxParamA(DAT_0057b2c4,(LPSTR)0x67,DAT_0057b2c0,(void *)local_d0,0);
  if (local_d4 == 1) {
  }
  else if (local_d4 == 2) {
    FUN_004ac150(8,&DAT_007174a8);
  }
  if (local_d4 != 0) {
    sprintf(local_cc,s__s_SaveGame_Net_007174ac,&DAT_006dd3f0);
    FUN_004ac150(1,local_cc);
    DAT_00589fd8 = 0;
    _DAT_00589fd4 = 1;
    FUN_00509b10(s_sending_SM_MSG_LOADED_GAME_START_007174bc);
    send_packet(0x82,0,0xfc,0,&local_d4,1);
    FUN_00509b10(s_sending_FILE_007174e0);
    if (local_d4 == 1) {
      show_main_page();
    }
    FUN_005068a0(0xfe,local_cc,0x62);
    FUN_00507c60();
  }
}
