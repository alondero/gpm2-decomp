// MATCH: exact
// Oracle function at virtual address 0x005094f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memcmp memcmp_hidden
#define memmove memmove_hidden
#include <windows.h>
#undef memcmp
#undef memmove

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
extern unsigned char DAT_0053ecd5;
extern unsigned char DAT_0053ecd7;
extern unsigned char DAT_00541ea8;
extern unsigned char DAT_00541eac;
extern unsigned char DAT_00541ead;
extern int DAT_0057b294;
extern unsigned char DAT_0057b2fe;
extern unsigned char DAT_00661100;
extern unsigned char DAT_0066dc37;
extern char s_Duplicate_FAST_packet__replaced_0071bd18[];
extern char s_Duplicate_SPEECH_packet__replace_0071bd38[];
extern char s_Duplicate_Stored_Packet_Prevente_0071bd5c[];
extern char s_Store_Packet_0071bd80[];
extern char s_str_0071bd90[];
extern char s_str_0071bda0[];
int FUN_00482840(undefined4 param_1,undefined4 param_2);
int FUN_00509a90(LPARAM param_1);
int FUN_0050a3d0(void);
int memcmp();
int memmove();

void FUN_005094f0(void)

{
  struct frame {
    int counter;
    unsigned char *source;
    unsigned char *packet;
  } f;
  
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00541eac
  _asm cmp eax, 1
  _asm je packet_type_return
  _asm xor eax, eax
  _asm mov al, byte ptr DAT_00541eac
  _asm cmp eax, 7
  _asm jne packet_type_body
packet_type_return:
  _asm jmp packet_function_end
packet_type_body:
    if (0 < DAT_0057b294) {
      f.source = &DAT_00541ea8;
      for (f.counter = 0; f.counter < DAT_0057b294; f.counter = f.counter + 1) {
        f.packet = &DAT_0053ecd0 + f.counter * 0x7f;
        _asm xor eax, eax
        _asm mov al, byte ptr DAT_00541eac
        _asm cmp eax, 3
        _asm jne packet_type_not3
        _asm jmp duplicate_compare
packet_type_not3:
          if (DAT_00541eac == '\x06') {
            if (((char)(&DAT_0053ecd4)[f.counter * 0x7f] == '\x06') &&
               ((int)(char)(&DAT_0053ecd5)[f.counter * 0x7f] == (uint)(byte)DAT_00541ead)) {
              memmove(&DAT_0053ecd0 + f.counter * 0x7f,&DAT_00541ea8,0x7f);
              FUN_00509a90(s_Duplicate_FAST_packet__replaced_0071bd18);
              return;
            }
          }
          else if ((DAT_00541eac == '\x02') &&
                  (*(char *)((int)&DAT_0053ecd7 + f.counter * 0x7f) == 'R')) {
            memmove(&DAT_0053ecd0 + f.counter * 0x7f,&DAT_00541ea8,0x7f);
            FUN_00509a90(s_Duplicate_SPEECH_packet__replace_0071bd38);
          }
duplicate_compare:
        if (memcmp(f.packet,f.source,(uint)DAT_0057b2fe) == 0) {
          FUN_00509a90(s_Duplicate_Stored_Packet_Prevente_0071bd5c);
          return;
        }
      }
    }
    FUN_00509a90(s_Store_Packet_0071bd80);
    f.source = &DAT_00541ea8;
    f.packet = &DAT_0053ecd0 + DAT_0057b294 * 0x7f;
    for (f.counter = 0; f.counter < (int)(uint)DAT_0057b2fe; f.counter = f.counter + 1) {
      *f.packet = *f.source;
      f.source = f.source + 1;
      f.packet = f.packet + 1;
    }
    *f.source = 0;
    DAT_0057b294 = DAT_0057b294 + 1;
    if (0x14 < DAT_0057b294) {
      FUN_00509a90(s_str_0071bd90);
      if (0x14 < DAT_0057b294) {
        FUN_0050a3d0();
      }
      if (99 < DAT_0057b294) {
        DAT_0057b294 = 99;
      }
      if (DAT_0066dc37 != '\0') {
        DAT_00661100 = 8;
        FUN_00482840(0x20,1);
      }
    }
    if (0x1e < DAT_0057b294) {
      FUN_00509a90(s_str_0071bda0);
      DAT_0057b294 = 0;
    }
packet_function_end:
  ;
}
