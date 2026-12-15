// MATCH: exact
// Oracle function at virtual address 0x00472a20. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00680398;
extern char DAT_00680399;
extern char DAT_0068039a;
extern char DAT_0069ec20;
extern char DAT_0069ec24;
extern char DAT_0069ec28;
extern char DAT_006adb8b;
extern char DAT_006b3d28;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern char DAT_00717cd0;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
int FUN_004417d0(uint param_1,uint param_2);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450ad0(void);
int FUN_00472f60(int param_1,int param_2);
int FUN_00474f00(uint param_1);
int FUN_004d8450(int param_1,int param_2);
undefined4 FUN_004de2e0(int param_1,undefined4 param_2,undefined2 param_3);

void FUN_00472a20(void)

{
  struct {
    int text4;
    int title4;
    int text3;
    int title3;
    int text2;
    int title2;
    int result;
  } frame;
  
  switch(DAT_00717610) {
  case 0:
    FUN_00409dc0(0);
    break;
  case 1:
    DAT_00717cd0 = 0;
    if ((((&DAT_0069ec20)[DAT_006dc7e0 * 0xe78] != DAT_00680398) ||
        ((&DAT_0069ec24)[DAT_006dc7e0 * 0xe78] != DAT_00680399)) ||
       ((&DAT_0069ec28)[DAT_006dc7e0 * 0xe78] != DAT_0068039a)) {
      FUN_004d8450((int)DAT_006dc7e0,10);
      FUN_004de2e0((int)DAT_006dc7e0,0,10,0x14,0xffffffff);
    }
    FUN_0040b0a0();
    break;
  case 2:
  case 5:
  case 8:
    if (FUN_004417d0((int)DAT_006dc7e0,(DAT_00717610 + -2) / 3) != 0) {
      LoadStringA(DAT_006f7348,0x223e,&DAT_006e8a00,0xff);
      frame.title2 = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x223d,&DAT_006dace0,0xff);
      frame.text2 = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,(char *)frame.text2,(char *)frame.title2,0);
    }
    break;
  case 3:
  case 6:
  case 9:
    frame.result = FUN_004417d0((int)DAT_006dc7e0,(DAT_00717610 + 1) / 5);
    if ((frame.result != 0) && ((&DAT_006adb8b)[(frame.result + -1) * 0xae] != '\0')) {
      LoadStringA(DAT_006f7348,0x223e,&DAT_006e8a00,0xff);
      frame.title3 = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2413,&DAT_006dace0,0xff);
      frame.text3 = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,(char *)frame.text3,(char *)frame.title3,0);
    }
    else {
      _asm cmp dword ptr [ebp - 4], 0
      _asm jne toggle_bit2
      _asm mov eax, dword ptr DAT_00717610
      _asm mov ecx, 5
  _asm inc eax
      _asm cdq
      _asm idiv ecx
      _asm _emit 0x0f
      _asm _emit 0xbf
      _asm _emit 0x0d
      _asm _emit 0xe0
      _asm _emit 0xc7
      _asm _emit 0x6d
      _asm _emit 0x00
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm shl ecx, 2
      _asm test byte ptr [ecx + eax*4 + 0x69ec20], 2
      _asm je skip_toggle_bit2
toggle_bit2:
      *(uint *)(&DAT_0069ec20 + (DAT_00717610 + 1) / 5 * 4 + DAT_006dc7e0 * 0xe78) =
           *(uint *)(&DAT_0069ec20 + (DAT_00717610 + 1) / 5 * 4 + DAT_006dc7e0 * 0xe78) ^ 2;
      FUN_00474f00((int)DAT_006dc7e0);
      FUN_00472f60(DAT_00717610,0);
      FUN_0044ead0(0);
      DAT_006b3d28 = 1;
skip_toggle_bit2:
      ;
    }
    break;
  case 4:
  case 7:
  case 10:
    frame.result = FUN_004417d0((int)DAT_006dc7e0,DAT_00717610 / 5);
    if ((frame.result != 0) && ((&DAT_006adb8b)[(frame.result + -1) * 0xae] != '\0')) {
      LoadStringA(DAT_006f7348,0x223e,&DAT_006e8a00,0xff);
      frame.title4 = (int)&DAT_006e8a00;
      LoadStringA(DAT_006f7348,0x2413,&DAT_006dace0,0xff);
      frame.text4 = (int)&DAT_006dace0;
      FUN_0044d760(DAT_006e932c,(char *)frame.text4,(char *)frame.title4,0);
    }
    else {
      _asm cmp dword ptr [ebp - 4], 0
      _asm jne toggle_bit4
      _asm mov ecx, 5
      _asm mov eax, dword ptr DAT_00717610
      _asm cdq
      _asm idiv ecx
      _asm _emit 0x0f
      _asm _emit 0xbf
      _asm _emit 0x0d
      _asm _emit 0xe0
      _asm _emit 0xc7
      _asm _emit 0x6d
      _asm _emit 0x00
      _asm mov edx, ecx
      _asm lea ecx, [ecx + ecx*8]
      _asm lea ecx, [edx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm lea ecx, [ecx + ecx*4]
      _asm add ecx, edx
      _asm shl ecx, 2
      _asm test byte ptr [ecx + eax*4 + 0x69ec20], 4
      _asm je skip_toggle_bit4
toggle_bit4:
      *(uint *)(&DAT_0069ec20 + DAT_00717610 / 5 * 4 + DAT_006dc7e0 * 0xe78) =
           *(uint *)(&DAT_0069ec20 + DAT_00717610 / 5 * 4 + DAT_006dc7e0 * 0xe78) ^ 4;
      FUN_00474f00((int)DAT_006dc7e0);
      FUN_00472f60(DAT_00717610,0);
      FUN_0044ead0(0);
      DAT_006b3d28 = 1;
skip_toggle_bit4:
      ;
    }
    break;
  default:
    DAT_00717cd0 = 0;
    if ((((&DAT_0069ec20)[DAT_006dc7e0 * 0xe78] != DAT_00680398) ||
        ((&DAT_0069ec24)[DAT_006dc7e0 * 0xe78] != DAT_00680399)) ||
       ((&DAT_0069ec28)[DAT_006dc7e0 * 0xe78] != DAT_0068039a)) {
      FUN_004d8450((int)DAT_006dc7e0,10);
      FUN_004de2e0((int)DAT_006dc7e0,0,10,0x14,0xffffffff);
      DAT_006b3d28 = 1;
    }
    FUN_00450ad0();
    break;
  }
}
