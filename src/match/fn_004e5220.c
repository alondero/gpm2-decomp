// MATCH: exact
// Oracle function at virtual address 0x004e5220. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_005be7c0;
extern short DAT_00645d02;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_records_dat_0071abbc[];
undefined4 FUN_00403510(LPCSTR param_1,LPCCH param_2,UINT param_3);
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);
int FUN_0044ead0(undefined4 param_1);
int FUN_00450160(int param_1,int param_2);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004cf1e0(void);
int FUN_004e54c0(void);
int FUN_004ea7b0(void);

void FUN_004e5220(void)

{
  int iVar1;

  
  switch (DAT_00717610) {
    case 0:
      break;
    case 1:
      if (DAT_00645d02 == 10) {
        FUN_004c3df0();
      }
      else if (DAT_00645d02 == 0xb) {
        FUN_004cf1e0();
      }
      else {
        FUN_004ea7b0();
      }
      break;
    case 2:
      LoadStringA(DAT_006f7348,0x3b84,&DAT_006dace0,0xff);
  iVar1 = (int)&DAT_006dace0;
      if (FUN_0044d760(DAT_006e932c,iVar1,s_Grand_Prix_Manager_2_00715030,1) == 1) {
        FUN_00450160(2,0);
        FUN_004e54c0();
        FUN_00403510(s_records_dat_0071abbc,&DAT_005be7c0,0x3c2);
        FUN_0044ead0(0);
      }
      break;
    default:
      FUN_00450ad0();
      break;
    }
}
