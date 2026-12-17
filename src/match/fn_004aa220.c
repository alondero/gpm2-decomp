// MATCH: exact
// Oracle function at virtual address 0x004aa220. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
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

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern char DAT_006adb20;
extern short DAT_006b1ca0;
extern short DAT_006b1ca2;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1fac;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern short _DAT_006b1ca8;
extern short _DAT_006b1caa;
extern char s___2d___2d___3d_00718c7c[];
extern char s___2d___2d___3d_00718c8c[];
int FUN_004039a0();
undefined * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
undefined4 * FUN_004aad90(undefined4 *param_1);
int FUN_004b4010(int param_1,uint param_2,int param_3,int param_4,int param_5,int param_6, int param_7);
undefined4 FUN_004c32f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
undefined4 FUN_00506c40(int param_1,int param_2,int param_3,uint param_4);
int rand();
int sprintf();


#pragma pack(push,1)
struct AA220Record {
  int data[6];
  short tail;
};
#pragma pack(pop)

void FUN_004aa220(void)

{
  struct {
    int random_choice;
    int cache26d5;
    int cache2670;
    int cache26d4;
    int cache3b2e;
    int cache26d3;
    int cache26d2;
    int cache26d1;
    int cache26d0;
    int cache26cf;
    int cache26ce;
    char input_record[28];
    int index;
    int row;
    int y;
    int ranking[39];
    char current_record[26];
    char pad2ca[2];
    unsigned char packet_count;
    char pad2c7[3];
    unsigned char packet_hour;
    unsigned char packet_minute;
    short packet_millis;
    int pad2c0;
    unsigned char packet_race_hour;
    unsigned char packet_race_minute;
    short packet_race_millis;
    char entries[416];
    char *cursor;
    int displayed;
    int total_count;
    int initial_zero;
    int right;
    char text[200];
    int x4;
    int driver;
    int x2;
    int last_driver;
    int packet_entries;
    int finishers;
    int x1;
    int first_three;
    char pad1c[8];
    short delta_hour;
    short delta_minute;
    short delta_millis;
    char padend[14];
  } f;

  f.initial_zero = 0;
  f.x1 = 0x32;
  f.x2 = 0x9b;
  f.x4 = 0xdc;
  f.right = 0x122;
  f.first_three = 0;
  f.last_driver = 0;
  f.cursor = f.entries;
  f.packet_entries = 0;
  FUN_0040bd30(0x5e);
  if (DAT_006b1fac != 0) {
    *(struct AA220Record *)f.current_record =
      *(struct AA220Record *)FUN_004aad90(f.input_record);
  }
  f.finishers = 0;
  f.index = 0;
  _asm jmp initial_scan_test
initial_scan_increment:
  f.index = f.index + 1;
initial_scan_test:
  _asm movsx eax, word ptr DAT_006b1fac
  _asm cmp eax, dword ptr [ebp - 0x38c]
  _asm jle initial_scan_done
  {
    if (FUN_004c32f0(0,(int)*(short *)(&DAT_006b1ca8 + f.index * 0x1a),
                     (int)*(short *)(&DAT_006b1caa + f.index * 0x1a),
                     (int)(&DAT_006b1cac)[f.index * 0xd],0,
                     (int)*(short *)(f.current_record + 8),
                     (int)*(short *)(f.current_record + 10),
                     (int)*(short *)(f.current_record + 12)) != 0) {
      f.finishers = f.finishers + 1;
    }
    _asm jmp initial_scan_increment
  }
initial_scan_done:
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x26ce,&DAT_006dace0,0xff);
  f.cache26ce = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26ce,0x32,0x32,6);
  DAT_006dd4f8 = 0xdc;
  LoadStringA(DAT_006f7348,0x26cf,&DAT_006dace0,0xff);
  f.cache26cf = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26cf,0x32,0x46,0);
  DAT_006dd4f8 = 0xb;
  LoadStringA(DAT_006f7348,0x26d0,&DAT_006dace0,0xff);
  f.cache26d0 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26d0,f.x1,0x78,0);
  LoadStringA(DAT_006f7348,0x26d1,&DAT_006dace0,0xff);
  f.cache26d1 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26d1,f.x2,0x78,0);
  LoadStringA(DAT_006f7348,0x26d2,&DAT_006dace0,0xff);
  f.cache26d2 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26d2,f.x4,0x78,0);
  LoadStringA(DAT_006f7348,0x26d3,&DAT_006dace0,0xff);
  f.cache26d3 = (int)&DAT_006dace0;
  FUN_004039a0(f.cache26d3,f.right,0x78,0);
  f.total_count = (int)DAT_006b1fac;
  if (3 < f.finishers) {
    f.index = 0;
    _asm jmp rank_large_test
rank_large_increment:
    f.index = f.index + 1;
rank_large_test:
    _asm mov eax, dword ptr [ebp - 0x38c]
    _asm cmp dword ptr [ebp - 0x28], eax
    _asm jle rank_large_done
    f.ranking[f.index + 3] = f.total_count - (f.finishers - f.index);
    _asm jmp rank_large_increment
rank_large_done:
    f.ranking[0] = f.total_count - 3;
    f.ranking[1] = f.total_count - 2;
    f.ranking[2] = f.total_count - 1;
  }
  else {
    f.index = 0;
    _asm jmp rank_small_test
rank_small_increment:
    f.index = f.index + 1;
rank_small_test:
    _asm mov eax, dword ptr [ebp - 0x38c]
    _asm cmp dword ptr [ebp - 0x28], eax
    _asm jle rank_small_done
    f.ranking[f.index] = f.total_count - (f.finishers - f.index);
    _asm jmp rank_small_increment
rank_small_done:
    ;
  }
  f.displayed = 0;
  f.y = 0x76;
  for (f.row = 0; f.row < f.finishers; f.row = f.row + 1) {
    f.index = f.ranking[f.row];
    f.driver = (int)(short)(&DAT_006b1ca0)[f.index * 0xd];
    f.y = f.y + 0x10;
    f.displayed = f.displayed + 1;
    if ((3 < f.finishers) && (f.row == 3)) {
      DAT_006dd4f8 = 0xdc;
      f.y = f.y + 6;
      LoadStringA(DAT_006f7348,0x3b2e,&DAT_006dace0,0xff);
      f.cache3b2e = (int)&DAT_006dace0;
      FUN_004039a0(f.cache3b2e,f.x1,f.y,0);
      f.y = f.y + 0x36;
    }
    if (f.displayed < 0x10) {
      if ((&DAT_0069eb3b)[*(short *)(f.driver * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
        DAT_006dd4f8 = 100;
        if (f.row < 3) {
          f.first_three = f.first_three + 1;
          f.last_driver = (int)(char)(&DAT_006adb20)
            [*(short *)(f.driver * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
        }
      }
      else {
        DAT_006dd4f8 = 0xb;
      }
      FUN_004039a0(FUN_004087b0((int)*(short *)(f.driver * 0x606 + 0x22 + DAT_00638ba8)),
                   f.x1,f.y,0);
      FUN_004039a0(&DAT_0069e0f0 +
                   (uint)(byte)(&DAT_0069eb30)
                   [*(short *)(f.driver * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14,
                   f.x2,f.y,0);
      sprintf(f.text,s___2d___2d___3d_00718c7c,
              (int)*(short *)(&DAT_006b1ca8 + f.index * 0x1a),
              (int)*(short *)(&DAT_006b1caa + f.index * 0x1a),
              (int)(&DAT_006b1cac)[f.index * 0xd]);
      FUN_004039a0(f.text,f.x4,f.y,0);
      f.delta_hour = *(short *)(&DAT_006b1ca8 + f.index * 0x1a) - *(short *)(f.current_record + 8);
      f.delta_minute = *(short *)(&DAT_006b1caa + f.index * 0x1a) - *(short *)(f.current_record + 10);
      f.delta_millis = (&DAT_006b1cac)[f.index * 0xd] - *(short *)(f.current_record + 12);
      if (f.delta_millis < 0) {
        f.delta_millis = f.delta_millis + 1000;
        f.delta_minute--;
      }
      if (f.delta_minute < 0) {
        f.delta_minute = f.delta_minute + 0x3c;
        f.delta_hour--;
      }
      if (f.delta_hour < 0) {
        LoadStringA(DAT_006f7348,0x26d4,&DAT_006dace0,0xff);
        f.cache26d4 = (int)&DAT_006dace0;
        FUN_004039a0(f.cache26d4,f.right,f.y,0);
      }
      else {
        sprintf(f.text,s___2d___2d___3d_00718c8c,(int)f.delta_hour,(int)f.delta_minute,
                (int)f.delta_millis);
        FUN_004039a0(f.text,f.right,f.y,0);
      }
      if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        f.cursor[0] = *(undefined1 *)(f.driver * 0x606 + 0x22 + DAT_00638ba8);
        f.cursor[1] = *(undefined1 *)(f.driver * 0x606 + 0x24 + DAT_00638ba8);
        f.cursor[3] = DAT_006dd4f8;
        f.cursor[4] = (undefined1)f.delta_hour;
        f.cursor[5] = (undefined1)f.delta_minute;
        *(short *)(f.cursor + 6) = f.delta_millis;
        f.cursor = f.cursor + 8;
        f.cursor[4] = (&DAT_006b1ca8)[f.index * 0x1a];
        f.cursor[5] = (&DAT_006b1caa)[f.index * 0x1a];
        *(short *)(f.cursor + 6) = (&DAT_006b1cac)[f.index * 0xd];
        f.cursor = f.cursor + 8;
        f.packet_entries = f.packet_entries + 1;
      }
    }
  }
  DAT_006dd4f8 = 100;
  LoadStringA(DAT_006f7348,0x2670,&DAT_006dace0,0xff);
  f.cache2670 = (int)&DAT_006dace0;
  sprintf(f.text,f.cache2670,(int)*(short *)(f.current_record + 8),
          (int)*(short *)(f.current_record + 10),(int)*(short *)(f.current_record + 12));
  FUN_004039a0(f.text,0x32,f.y + 0x20,0);
  LoadStringA(DAT_006f7348,0x26d5,&DAT_006dace0,0xff);
  f.cache26d5 = (int)&DAT_006dace0;
  sprintf(f.text,f.cache26d5,(int)_DAT_006b1ca8,(int)_DAT_006b1caa,(int)DAT_006b1cac);
  FUN_004039a0(f.text,0x32,f.y + 0x30,0);
  if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
    f.packet_count = (unsigned char)f.packet_entries;
    f.packet_hour = (unsigned char)*(short *)(f.current_record + 8);
    f.packet_minute = (unsigned char)*(short *)(f.current_record + 10);
    f.packet_millis = *(short *)(f.current_record + 12);
    f.packet_race_hour = DAT_006b1ca8;
    f.packet_race_minute = DAT_006b1caa;
    f.packet_race_millis = DAT_006b1cac;
    _asm mov eax, dword ptr [ebp - 0x118]
    _asm lea ecx, [ebp - 0x2c8]
    _asm sub eax, ecx
    _asm sar eax, 3
    _asm shl eax, 3
    _asm push eax
    _asm lea eax, [ebp - 0x2c8]
    _asm push eax
    _asm push 0
    _asm push 0xfe
    _asm push 0
    _asm push 0x1c
    _asm call FUN_00506c40
    _asm add esp, 0x18
  }
  _asm cmp dword ptr DAT_0057b2ee, 0
  _asm je offline_tail
  _asm jmp tail_done
offline_tail:
  if (1 < f.first_three) {
    FUN_004b4010(0x49,1,0x15,0,0,0,0);
  }
  else if (f.first_three == 1) {
    FUN_004b4010(0x49,1,0x13,f.last_driver,0,0,0);
  }
  else {
    f.driver = (rand() * 3) / 0x7fff;
    f.random_choice = f.driver;
    _asm jmp random_dispatch
random_case0:
    FUN_004b4010(0x49,1,0xe,(int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae],0,0,0);
    _asm jmp tail_done
random_case1:
    if (f.finishers == 0) {
      FUN_004b4010(0x49,1,0x10,0,0,0,0);
    }
    else if (f.finishers == 1) {
      FUN_004b4010(0x49,1,0x12,0,0,0,0);
    }
    else {
      if (3 < f.finishers) {
        f.finishers = 3;
      }
      FUN_004b4010(0x49,1,0x11,f.finishers,0,0,0);
    }
    _asm jmp tail_done
random_case2:
    FUN_004b4010(0x49,1,0x16,(int)(char)(&DAT_006adb20)[DAT_006b1ca2 * 0xae],0,0,0);
    _asm jmp tail_done
    _asm jmp tail_done
random_dispatch:
    _asm cmp dword ptr [ebp - 0x3d4], 0
    _asm je random_case0
    _asm cmp dword ptr [ebp - 0x3d4], 1
    _asm je random_case1
    _asm cmp dword ptr [ebp - 0x3d4], 2
    _asm je random_case2
    _asm jmp tail_done
  }
tail_done:
  ;
}
