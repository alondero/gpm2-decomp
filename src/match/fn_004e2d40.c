// MATCH: exact
// Oracle function at virtual address 0x004e2d40. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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

extern short page_context;
extern int page_choice_2;
extern short race_index;
extern char DAT_0069f3e2;
extern unsigned char season_number;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_0071aa94;
int draw_number(int a1, int a2, int a3, int a4);
int FUN_00403950(char *param_1, int param_2, int param_3, int param_4);
int draw_text(byte *param_1,int param_2,int param_3,int param_4);
int draw_line();
int draw_page_background(char param_1);
int FUN_004111c0(int param_1, int param_2);
int FUN_0047c3e0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9);
int sprintf();
int strcpy();

void draw_achievement_graph_page(void)

{
  struct frame {
    char *slot7;
    char *slot6;
    char *slot5;
    char *slot4;
    char *slot3;
    char *slot2;
    char *slot1;
    char *slot0;
    int unused_41;
    int loop;
    uint scaledmax;
    int rowy;
    uint helper;
    uint widtharea;
    uint maxval;
    uint step;
    uint barheight;
    int drivers;
    int xbase;
    int ybase;
    char local_68 [92];
    undefined4 local_c;
    uint local_8;
  } f;
  
  f.xbase = 0x1e;
  f.loop = 0;
  f.local_c = 0;
  f.widtharea = 0x10e;
  f.ybase = 0x163;
  f.unused_41 = 0x41;
  f.helper = 0;
  f.maxval = 0;
  draw_page_background(0x3e);
  text_colour = 0xb;
  LoadStringA(app_instance,0x3b08,&text_buffer,0xff);
  f.slot0 = &text_buffer;
  draw_text(f.slot0,0x3c,0x2b,4);
  f.drivers = (uint)season_number;
  if ((race_index == 0) && (page_context == 10)) {
    f.drivers = f.drivers + 1;
  }
  if (page_choice_2 == 0) {
    f.local_8 = 0x10;
    f.rowy = f.ybase;
    text_colour = 0xb;
    for (f.loop = 0x10; 0 < f.loop; f.loop = f.loop - 1) {
      switch (f.loop) {
      case 1:
        LoadStringA(app_instance,0x105e,&text_buffer,0xff);
        f.slot1 = &text_buffer;
        strcpy(f.local_68,f.slot1);
        break;
      case 2:
        LoadStringA(app_instance,0x105f,&text_buffer,0xff);
        f.slot2 = &text_buffer;
        strcpy(f.local_68,f.slot2);
        break;
      case 3:
        LoadStringA(app_instance,0x1060,&text_buffer,0xff);
        f.slot3 = &text_buffer;
        strcpy(f.local_68,f.slot3);
        break;
      default:
        LoadStringA(app_instance,0x1061,&text_buffer,0xff);
        f.slot4 = &text_buffer;
        sprintf(f.local_68,f.slot4,f.loop);
        break;
      }
      draw_line(draw_text(f.local_68,f.xbase,f.rowy - 8,0) + 2,f.rowy + 1,0x3c,f.rowy + 1,10);
      f.rowy = f.rowy - 0x10;
    }
  }
  else {
    for (f.loop = 0; f.loop < (f.drivers + 0); f.loop = f.loop + 1) {
      if ((int)f.maxval < FUN_004111c0((int)player_team,f.loop)) {
        f.maxval = FUN_004111c0((int)player_team,f.loop);
      }
    }
    f.local_8 = f.maxval;
    if ((f.maxval / 10) * 10 != f.maxval) {
      f.maxval = ((f.maxval / 10) + 1) * 10;
    }
    f.maxval = f.maxval / 10;
    if ((f.maxval / 10) * 10 != f.maxval) {
      f.maxval = ((f.maxval / 10) + 1) * 10;
    }
    f.step = f.maxval <= 1 ? 1 : f.maxval;
    f.scaledmax = f.step * 10;
    f.rowy = f.ybase;
    f.widtharea = 0xfd;
    text_colour = 0xb;
    for (f.loop = 0; f.loop < 0xb; f.loop = f.loop + 1) {
      draw_line(draw_number(f.loop * f.step,f.xbase,f.rowy - 8,0) + 2,f.rowy + 1,f.xbase + 0x1e,f.rowy + 1,10);
      f.rowy = f.rowy - 0x19;
    }
  }
  draw_line(f.xbase + 0x1e,f.ybase + 1,0x23f,f.ybase + 1,10);
  draw_line(f.xbase + 0x1e,f.ybase - f.widtharea,f.xbase + 0x1e,f.ybase + 1,10);
  for (f.loop = 0; f.loop < (f.drivers + 0); f.loop = f.loop + 1) {
    if (page_choice_2 == 0) {
      f.barheight = (0xf - *(short *)((unsigned char (*)[0x1c])(&DAT_0069f3e2 + player_team * 0xe78))[f.loop]) * 0x10;
    }
    else {
      f.helper = FUN_004111c0((int)player_team,f.loop);
      f.barheight = ((f.widtharea + 0) * f.helper) / f.scaledmax;
    }
    FUN_0047c3e0(f.loop * 0x23 + 0x3c,f.ybase,0x1e,-f.barheight,8,0xc,0xdc,0xca,0xbc);
    sprintf(f.local_68,&DAT_0071aa94,f.loop + 0x7cc);
    FUN_00403950(f.local_68,f.loop * 0x23 + 0x43,0x168,0);
  }
  text_colour = 0xdc;
  LoadStringA(app_instance,0x1062,&text_buffer,0xff);
  f.slot5 = &text_buffer;
  draw_text(f.slot5,300,400,0);
  text_colour = 0xdc;
  if (page_choice_2 == 0) {
    LoadStringA(app_instance,0x1063,&text_buffer,0xff);
    f.slot6 = &text_buffer;
    draw_text(f.slot6,0x3c,0x46,0);
  }
  else {
    LoadStringA(app_instance,0x1064,&text_buffer,0xff);
    f.slot7 = &text_buffer;
    draw_text(f.slot7,0x3c,0x46,0);
  }
}
