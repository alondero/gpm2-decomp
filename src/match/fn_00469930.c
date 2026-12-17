// MATCH: exact
// Oracle function at virtual address 0x00469930. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef strcpy
#undef strrchr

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

extern char DAT_00680f70;
extern char DAT_00692f7c;
extern int DAT_0069c994;
extern unsigned char DAT_0069f2a1;
extern char DAT_006adb8b;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char DAT_006b9560;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_00715080;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
undefined * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1,int param_2,int param_3,int param_4,int param_5,char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004126e0(void);
int FUN_004417d0(uint param_1,uint param_2);
int FUN_004a7e80(int param_1,int param_2,int param_3,uint param_4);
int FUN_004a8dd0(int param_1,int param_2,uint *param_3);
undefined4 FUN_004ce400(undefined4 param_1,undefined4 param_2,int param_3);
char * FUN_00520450(char *param_1);
int strcpy();
int strrchr();

void FUN_00469930(void)

{
  struct frame {
    int stringptr;
    int row;
    int x;
    int pit;
    char *split;
    char *name;
    int total;
    int status;
    int iconx;
    int rowcopy;
    int target;
    char text[52];
    int driver;
    int modeflag;
    int scan;
    uint out[1];
  } f;
  
  f.iconx = 0x8b;
  f.x = 0x10;
  f.modeflag = 0;
  if (DAT_00715080 != ']') {
    f.modeflag = 1;
  }
  FUN_0040bd30(0x5d);
  if (f.modeflag != 0) {
    for (f.row = 0; f.row < 3; f.row = f.row + 1) {
      _asm movsx eax, word ptr DAT_006dc7e0
      _asm lea eax, [eax + eax*2]
      _asm lea eax, [eax + eax*8]
      _asm shl eax, 4
      _asm mov ecx, dword ptr [ebp - 0x6c]
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm movsx eax, word ptr DAT_006b47fa[eax + ecx]
      _asm test eax, eax
      _asm jl FIRST_ROW_DONE
      FUN_004a7e80((int)DAT_006dc7e0,f.row,f.row,0x7fff);
FIRST_ROW_DONE:
      ;
    }
    for (f.row = 0; f.row < 3; f.row = f.row + 1) {
      _asm movsx eax, word ptr DAT_006dc7e0
      _asm lea eax, [eax + eax*2]
      _asm lea eax, [eax + eax*8]
      _asm shl eax, 4
      _asm mov ecx, dword ptr [ebp - 0x6c]
      _asm lea ecx, [ecx + ecx*8]
      _asm shl ecx, 4
      _asm movsx eax, word ptr DAT_006b47fa[eax + ecx]
      _asm test eax, eax
      _asm jl SECOND_ROW_DONE
      {
        _asm movsx eax, word ptr DAT_006dc7e0
        _asm mov ecx, eax
        _asm lea eax, [eax + eax*8]
        _asm lea eax, [ecx + eax*4]
        _asm lea eax, [eax + eax*4]
        _asm lea eax, [eax + eax*4]
        _asm add eax, ecx
        _asm mov al, byte ptr DAT_0069f2a1[eax*4]
        _asm and eax, 0xff
        _asm test eax, eax
        _asm jne PIT_STATUS3
        FUN_004a8dd0((int)DAT_006dc7e0,f.row,f.out);
        _asm test eax, eax
        _asm jne PIT_BODY
PIT_STATUS3:
        f.status = 3;
        goto PIT_DRAW;
PIT_BODY:
        f.target = 0;
        f.total = 0;
        for (f.pit = 0; f.pit < 0x13; f.pit = f.pit + 1) {
          if (FUN_004ce400(DAT_0069c994,f.row,f.pit) != 0) {
            f.target = f.target + 100;
            _asm mov eax, dword ptr [ebp - 0x6c]
            _asm lea eax, [eax + eax*8]
            _asm shl eax, 4
            _asm mov ecx, dword ptr DAT_0069c994
            _asm lea ecx, [ecx + ecx*2]
            _asm lea ecx, [ecx + ecx*8]
            _asm shl ecx, 4
            _asm add eax, ecx
            _asm mov ecx, dword ptr [ebp - 0x64]
            _asm movsx eax, word ptr DAT_006b47ae[eax + ecx*2]
            _asm add dword ptr [ebp - 0x58], eax
          }
        }
        _asm mov eax, dword ptr [ebp - 0x48]
        _asm cmp dword ptr [ebp - 0x58], eax
        _asm jne PIT_NOT_EQUAL
        f.status = 0;
        goto PIT_STATUS_DONE;
PIT_NOT_EQUAL:
        if (f.total < f.target / 2) {
          f.status = 2;
        }
        else {
          f.status = 1;
        }
PIT_STATUS_DONE:
        ;
PIT_DRAW:
        FUN_004091c0(f.status,f.row * 0xd7 + 10,0x14d,0x28,0x2c,DAT_006f7344 + 15000);
      }
SECOND_ROW_DONE:
      ;
    }
    FUN_004126e0();
  }
  for (f.row = 0; f.row < 3; f.row = f.row + 1) {
    f.driver = FUN_004417d0((int)DAT_006dc7e0,f.row);
    if (f.driver != 0) {
      f.driver = f.driver + -1;
      f.rowcopy = f.row;
      FUN_004091c0(f.rowcopy,f.x,0xfd,0x21,0x21,DAT_00713cf0);
      for (f.scan = 0; f.scan < 3; f.scan = f.scan + 1) {
        if (*(int *)(&DAT_00680f70 + f.scan * 4) == f.driver) break;
      }
      FUN_004091c0(f.scan,f.iconx,0xdd,0x40,0x40,DAT_006f7344);
      if ((&DAT_006adb8b)[f.driver * 0xae] != '\0') {
        FUN_004091c0(0,f.iconx + 0xc,0xeb,0x28,0x24,&DAT_006b9560);
      }
      DAT_006dd4f8 = 0xb;
      strcpy(f.text,(char *)FUN_004087b0(f.driver));
      f.name = FUN_00520450(f.text);
      FUN_004039a0(f.name,*(int *)(&DAT_00692f7c + (f.row + 3) * 0x40) + 5,0x1b2,0);
      f.split = strrchr(f.text,0x20);
      if (f.split != (char *)0x0) {
        *f.split = '\0';
        FUN_004039a0(f.text,*(int *)(&DAT_00692f7c + (f.row + 3) * 0x40) + 5,0x1a2,0);
      }
    }
    else {
      LoadStringA(DAT_006f7348,0x1c01,&DAT_006dace0,0xff);
      f.stringptr = (int)&DAT_006dace0;
      FUN_004039a0(f.stringptr,f.x + 0x46,0x1a5,0);
    }
    f.iconx = f.iconx + 0xd7;
    f.x = f.x + 0xd7;
  }
}
