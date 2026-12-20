// MATCH: exact
// Oracle function at virtual address 0x00454f30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#undef strlen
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

extern short DAT_00645d02;
extern char DAT_00692f74;
extern char DAT_00692f78;
extern char DAT_00692f80;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069f16c;
extern char DAT_006b47ae;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern unsigned char DAT_00715f80;
extern char DAT_00717808;
extern char DAT_0071780c;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_004039a0(byte *param_1,int param_2,int param_3,int param_4);
int FUN_00407d40(int param_1,undefined4 param_2);
void FUN_004097f0(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
int FUN_00456dc0(int param_1,int param_2,undefined4 param_3,undefined1 param_4,int param_5);
int FUN_0045b510(int param_1,int param_2,int param_3);
undefined * FUN_0045b630(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5);
int FUN_00476150(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6, byte param_7);
int FUN_004c9950(int param_1,int param_2);
int sprintf();
int strcpy();
size_t strlen();
int strrchr();

void FUN_00454f30(int param_1)

{
  struct {
    char *pc;
    int scan;
    int yrow;
    int first;
    int second;
    int signwidth;
    int savedcolor;
    int zero;
    int offer;
    int row;
    int otherrank;
    int scan2;
    int halfwidth;
    int rank;
    char sign;
    char signnul;
    undefined1 pad_sign[2];
    char text [40];
    int unused15;
  } f;
  
  f.sign = 0;
  f.signnul = 0;
  f.unused15 = 0xf;
  if (param_1 < 0xb) {
    f.row = param_1 + 5;
    DAT_006dd4f8 = 0xb;
  }
  else {
    f.row = param_1 - 6;
    DAT_006dd4f8 = 0xb;
  }
  if (((param_1 == 9) || (param_1 == 8)) || (param_1 == 0x10)) {
    }
    else {
    if (param_1 == 10) {
      DAT_006dd4f8 = 0xb;
      f.row = f.row - 2;
    }
    strcpy(f.text,(&PTR_s_Electrical_System_0071d330)[param_1]);
    FUN_004039a0(f.text,
                 (*(int *)(&DAT_00692f74 + f.row * 0x40) + 0x1e) - (FUN_00407d40((int)f.text,0) >> 1),
                 *(int *)(&DAT_00692f78 + f.row * 0x40) - 0xe,0);
    if (DAT_00645d02 != 6) {
      f.otherrank = FUN_00456dc0(DAT_0069c994,DAT_0069c998,param_1,0,2);
      sprintf(f.text,&DAT_00717808,FUN_0045b630(DAT_0069c994,DAT_0069c998,param_1,f.otherrank,(uint *)&f.rank));
    }
    else {
      f.offer = FUN_004c9950(DAT_0069c994,param_1);
      sprintf(f.text,&DAT_0071780c,FUN_0045b630(0,0,param_1,f.offer,(uint *)&f.rank));
    }
    if ((0xc < strlen(f.text)) && (strrchr(f.text,0x20) != (char *)0x0)) {
      f.pc = strrchr(f.text,0x20);
      *f.pc = '\0';
    }
    f.halfwidth = FUN_00407d40((int)f.text,0) >> 1;
    if (((DAT_00645d02 == 0) || (DAT_00645d02 == 6)) &&
        ((DAT_006dc7e0 != DAT_0069c994 && (param_1 != 10)))) {
      f.savedcolor = (int)DAT_006dd4f8;
      f.zero = 0;
      f.yrow = *(int *)(&DAT_00692f80 + f.row * 0x40);
      if (DAT_00645d02 == 6) {
        f.rank = FUN_004c9950((int)DAT_006dc7e0,param_1);
        f.otherrank = FUN_004c9950(DAT_0069c994,param_1);
      }
      else {
        FUN_0045b630((int)DAT_006dc7e0,DAT_0069c998,param_1,0,(uint *)&f.rank);
        for (f.scan = 0; (int)f.scan < (int)(uint)(byte)(&DAT_00715f80)[param_1]; f.scan = f.scan + 1) {
          if ((&DAT_0069f16c)[(int)DAT_006dc7e0 * 0xe78 + param_1 * 0x10 + (uint)f.scan] == f.rank) break;
        }
        f.rank = f.scan;
        FUN_0045b630(DAT_0069c994,DAT_0069c998,param_1,0,(uint *)&f.otherrank);
        for (f.scan = 0; (int)f.scan < (int)(uint)(byte)(&DAT_00715f80)[param_1]; f.scan = f.scan + 1) {
          if ((&DAT_0069f16c)[DAT_0069c994 * 0xe78 + param_1 * 0x10 + (uint)f.scan] == f.otherrank) break;
        }
        f.otherrank = f.scan;
      }
      f.first = FUN_0045b510((int)DAT_006dc7e0,param_1,f.rank);
      f.second = FUN_0045b510(DAT_0069c994,param_1,f.otherrank);
      if (f.first == (f.second + 0)) {
        f.sign = 0x3d;
      }
      else if (f.first < (f.second + 0)) {
        f.sign = 0x2b;
      }
      else if ((f.second + 0) < f.first) {
        f.sign = 0x2d;
      }
      f.signwidth = FUN_00407d40((int)&f.sign,f.zero);
      DAT_006dd4f8 = 10;
      FUN_004039a0(&f.sign,
                   ((*(int *)(&DAT_00692f74 + f.row * 0x40) + 0x1e) - (f.signwidth + f.halfwidth + 2)) + 1,
                   f.yrow,f.zero);
      FUN_004039a0(&f.sign,*(int *)(&DAT_00692f74 + f.row * 0x40) + f.halfwidth + 0x21,f.yrow,f.zero);
      DAT_006dd4f8 = 0xdc;
      FUN_004039a0(&f.sign,
                   (*(int *)(&DAT_00692f74 + f.row * 0x40) + 0x1e) - (f.signwidth + f.halfwidth + 2),
                   f.yrow - 1,f.zero);
      FUN_004039a0(&f.sign,*(int *)(&DAT_00692f74 + f.row * 0x40) + f.halfwidth + 0x20,f.yrow - 1,f.zero);
      DAT_006dd4f8 = (char)f.savedcolor;
    }
    FUN_004039a0(f.text,(*(int *)(&DAT_00692f74 + f.row * 0x40) + 0x1e) - f.halfwidth,
                 *(int *)(&DAT_00692f80 + f.row * 0x40) - 1,0);
    if ((param_1 != 10) && (DAT_00645d02 != 6)) {
      FUN_00476150(*(int *)(&DAT_00692f74 + f.row * 0x40) - 6,
                   *(int *)(&DAT_00692f80 + f.row * 0x40) + 0xe,0x44,8,
                   (int)((short (*)[3][0x48])&DAT_006b47ae)[DAT_0069c994][DAT_0069c998][param_1],100,4);
      FUN_0045b630(DAT_0069c994,DAT_0069c998,param_1,0,(uint *)&f.rank);
      for (f.scan2 = 0; (int)f.scan2 < 0x10; f.scan2 = f.scan2 + 1) {
        if (((unsigned char (*)[0x10])(&DAT_0069f16c + DAT_0069c994 * 0xe78 + f.scan2))[param_1][0] == f.rank) break;
      }
      f.rank = f.scan2;
      f.rank = FUN_0045b510(DAT_0069c994,param_1,f.rank) / 10;
      f.rank = (f.rank < 9 ? f.rank : 9) > 0 ? (f.rank < 9 ? f.rank : 9) : 0;
      FUN_004097f0(f.rank,*(int *)(&DAT_00692f74 + f.row * 0x40) - 7,
                   *(int *)(&DAT_00692f78 + f.row * 0x40),5,0x2c,DAT_006e8ed0 + 0xe2e0);
    }
  }
}
