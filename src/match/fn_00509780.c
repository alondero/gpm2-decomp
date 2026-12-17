// MATCH: exact
// Oracle function at virtual address 0x00509780. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memmove memmove_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memmove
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

extern unsigned char DAT_0053ecd0;
extern unsigned char DAT_0053ecd4;
extern unsigned char DAT_00541ea8;
extern char DAT_0054e7fa;
extern int DAT_0057b294;
extern unsigned char DAT_0057b2fe;
extern char s_BATON_BACK___message_sent_for_im_0071bdc4[];
extern char s_Stored_Packets_Sent_0071bdb0[];
extern char s_packet_bin____d_0071be18[];
extern char s_packet_bin____d__done__d_0071bdfc[];
char FUN_00508590(char param_1);
int FUN_00509060(undefined1 param_1,int param_2);
int FUN_00509a90(LPARAM param_1);
int memmove();
int sprintf();

void FUN_00509780(void)

{
  struct {
    char final_text[100];
    char done_text[100];
    int copy_index;
    char tag;
    char pad[3];
    byte *out;
    byte *packet;
    int packet_index;
  } f;

  _asm cmp dword ptr DAT_0057b294, 1
  _asm jge queue_body
  _asm jmp queue_done
queue_body:
  {
    FUN_00509a90(s_Stored_Packets_Sent_0071bdb0);
    f.packet_index = 0;
    do {
      f.out = &DAT_00541ea8;
      f.packet = &DAT_0053ecd0 + f.packet_index * 0x7f;
      DAT_0057b2fe = *f.packet;
      f.tag = f.packet[4];
      for (f.copy_index = 0; f.copy_index < (int)(uint)DAT_0057b2fe; f.copy_index = f.copy_index + 1) {
        *f.out = *f.packet;
        f.packet = f.packet + 1;
        f.out = f.out + 1;
      }
      *f.out = 0;
      if (FUN_00508590(f.tag) == '\0') {
        for (f.copy_index = 0; f.copy_index < DAT_0057b294 - f.packet_index; f.copy_index = f.copy_index + 1) {
          memmove(&DAT_0053ecd0 + f.copy_index * 0x7f,&DAT_0053ecd0 + (f.packet_index + f.copy_index) * 0x7f,0x7f);
        }
        if ((DAT_0057b294 -= f.packet_index) < 0) {
          DAT_0057b294 = 0;
        }
        if (DAT_0054e7fa == '\x01') {
          FUN_00509060(1,0);
          FUN_00509a90(s_BATON_BACK___message_sent_for_im_0071bdc4);
        }
        sprintf(f.done_text,s_packet_bin____d__done__d_0071bdfc,DAT_0057b294,f.packet_index);
        FUN_00509a90(f.done_text);
        return;
      }
      f.packet_index = f.packet_index + 1;
    } while (f.packet_index < DAT_0057b294);
    DAT_0057b294 = 0;
    sprintf(f.final_text,s_packet_bin____d_0071be18,DAT_0057b294);
    FUN_00509a90(f.final_text);
  }
queue_done:
  ;
}
