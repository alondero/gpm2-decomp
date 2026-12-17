// MATCH: exact
// Oracle function at virtual address 0x00451a80. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_0069c998;
extern byte DAT_0069cf0c;
extern char DAT_0069def0;
extern char DAT_0069def2;
extern char DAT_0069def4;
extern char DAT_0069defc;
extern char DAT_0069defd;
extern char DAT_0069df01;
extern char DAT_0069e0f0;
extern char DAT_0069e890;
extern short DAT_0069eb24;
extern byte DAT_0069eb30;
extern byte DAT_0069eb32;
extern byte DAT_0069eb35;
extern byte DAT_0069eb37;
extern byte DAT_0069eb38;
extern byte DAT_0069eb3b;
extern char DAT_006b60d0;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006f7348;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern char s________0071764c[];
extern char s_compicon_edy_00717654[];
undefined4 FUN_00403460(LPCSTR param_1,LPVOID param_2,UINT param_3,char param_4);
int FUN_004037b0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_004432a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5);
int FUN_004433b0(undefined4 param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5);
int FUN_0044d6a0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
int FUN_00452350(uint param_1);
char * FUN_00477ad0(char *param_1,char *param_2);
int FUN_0049d850(int param_1,int param_2,int param_3,int param_4);
int FUN_004f05b0(int param_1,undefined4 param_2,undefined4 param_3);

void FUN_00451a80(int param_1)

{
  struct {
    int tempy;
    int cache;
    int value;
    int driverloop;
    char bitmap[1024];
    int coord;
    int x;
    int icons;
    char filename[152];
    int count;
  } frame;
  
  frame.icons = 0;
  DAT_006dd4f8 = 0xb;
  frame.x = 0x7e;
  FUN_004433b0(&DAT_0069e890 + (char)(&DAT_0069def0)[DAT_006e8b04 * 0x20] * 0x14,frame.x,0x69,0x46,0);
  frame.coord = FUN_004037b0((int)*(short *)(&DAT_0069def4 + DAT_006e8b04 * 0x20),frame.x,0xa5,0);
  LoadStringA(DAT_006f7348,0x23af,&DAT_006dace0,0xff);
  frame.cache = (int)&DAT_006dace0;
  FUN_004039a0(frame.cache,frame.coord + 3,0xa5,0);
  FUN_004037b0((int)*(short *)(&DAT_0069def2 + DAT_006e8b04 * 0x20),frame.x,0x91,0);
  FUN_004433b0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14,frame.x,0x7d,100,0
              );
  FUN_004432a0((int)(char)(&DAT_0069defc)[DAT_006e8b04 * 0x20],frame.x,0xb9,0x28,0);
  frame.count = 0;
  for (frame.driverloop = 0; frame.driverloop < 0xd; frame.driverloop = frame.driverloop + 1) {
    if (((byte)(&DAT_0069eb35)[frame.driverloop * 0xe78] == DAT_006e8b04) &&
       ((byte)(&DAT_0069eb3b)[frame.driverloop * 0xe78] != 2)) {
      _asm mov eax, dword ptr [ebp - 0x4ac]
      _asm cmp dword ptr DAT_0069c998, eax
      _asm je driver_row_done
      frame.count = frame.count + 1;
      frame.tempy = frame.icons;
      frame.icons = frame.icons + 1;
      FUN_004433b0(&DAT_0069e0f0 + (uint)(byte)(&DAT_0069eb30)[frame.driverloop * 0xe78] * 0x14,0x11d,
                   frame.tempy * 0xf + 0x69,100,0);
driver_row_done:
      ;
    }
  }
  if (frame.count == 0) {
    FUN_004433b0(s________0071764c,0x11d,0x69,100,0);
  }
  FUN_004039a0((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[DAT_006e8b04 * 0x20]],0xfa,0xb9,0)
  ;
  frame.coord = 0xaa;
  FUN_00477ad0(&DAT_006b60d0 + (char)(&DAT_0069defd)[DAT_006e8b04 * 0x20] * 0x14,frame.filename);
  if (0 <= DAT_0069c998) {
    FUN_00403460(s_compicon_edy_00717654,frame.bitmap,0x400,
                 (&DAT_0069eb32)[DAT_0069c998 * 0xe78]);
    if ((&DAT_0069eb3b)[DAT_0069c998 * 0xe78] != '\x02') {
      DAT_006dd4f8 = 10;
      DAT_006dd4f8 = 0xe0;
    }
    if (FUN_00452350((&DAT_0069eb35)[DAT_0069c998 * 0xe78]) != 0) {
      FUN_00477ad0(&DAT_006b60d0 +
                   (char)(&DAT_0069defd)[(uint)(byte)(&DAT_0069eb35)[DAT_0069c998 * 0xe78] * 0x20] *
                   0x14,frame.filename);
    }
  }
  FUN_0049d850(0x1e,0x148,200,0x3c);
  if ((byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] == DAT_006e8b04) {
    frame.value = (uint)DAT_0069cf0c - (int)DAT_0069eb24;
    _asm movsx eax, word ptr DAT_006dc7e0
    _asm mov ecx, eax
    _asm lea eax, [eax + eax*8]
    _asm lea eax, [ecx + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm lea eax, [eax + eax*4]
    _asm add eax, ecx
    _asm mov al, byte ptr DAT_0069eb35[eax*4]
    _asm and eax, 0xff
    _asm movsx ecx, word ptr DAT_006dc7e0
    _asm mov edx, ecx
    _asm lea ecx, [ecx + ecx*8]
    _asm lea ecx, [edx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm lea ecx, [ecx + ecx*4]
    _asm add ecx, edx
    _asm mov cl, byte ptr DAT_0069eb38[ecx*4]
    _asm and ecx, 0xff
    _asm cmp eax, ecx
    _asm jne team_value_done
    if ((&DAT_0069eb38)[DAT_006dc7e0 * 0xe78] != '') {
      frame.value = frame.value + ((byte)(&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] - 1) * 0x10;
    }
team_value_done:
    ;
    if ((&DAT_0069eb37)[DAT_006dc7e0 * 0xe78] == '\0') {
      FUN_004f05b0(0xffffffff,
                   &DAT_006b60d0 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x14,
                   frame.value);
    }
    else {
      FUN_004f05b0(0,&DAT_006b60d0 + (uint)(byte)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78] * 0x14,
                   frame.value);
    }
    FUN_0044d6a0(0x1e,0x148,200,0x3c);
  }
  if (param_1 != 0) {
    FUN_0044d6a0(0x9b,0x50,0xfa,300);
  }
}
