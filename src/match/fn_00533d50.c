// MATCH: exact
// Oracle function at virtual address 0x00533d50. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define DdeCreateStringHandleA DdeCreateStringHandleA_hidden
#define DdeFreeStringHandle DdeFreeStringHandle_hidden
#define DdeInitializeA DdeInitializeA_hidden
#define DdeNameService DdeNameService_hidden
#include <windows.h>
typedef void *HDDEDATA;
typedef void *HSZ;
#undef DdeCreateStringHandleA
#undef DdeFreeStringHandle
#undef DdeInitializeA
#undef DdeNameService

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

extern unsigned char DAT_00007f02;
extern int DAT_005424ec;
extern unsigned int DAT_005425bc;
extern int DAT_005488f8;
extern unsigned int DAT_005498d8;
extern int DAT_0054b97c;
extern int DAT_0054ba60;
extern unsigned char DAT_0054cb10;
extern unsigned char DAT_0054cb90;
extern int DAT_0054ce80;
extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
extern unsigned char DAT_006dace0;
extern int DAT_006f7348;
extern unsigned char DAT_0071c800;
extern unsigned char DAT_0071c8c8;
extern unsigned int DAT_0071c8cc;
extern int DAT_0071c8dc;
extern unsigned int _DAT_0054cb58;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_NDDEAPI_DLL_0071c8e8[];
int __stdcall DdeCreateStringHandleA(int, int, int);
int __stdcall DdeFreeStringHandle(int, int);
int __stdcall DdeInitializeA(int, int, int, int);
int __stdcall DdeNameService(int, int, int, int);
int FUN_00509e50(int param_1);
HDDEDATA FUN_00534030();
int FUN_00534e70(int param_1, char *param_2, int param_3, int param_4);
int FUN_00535c10(int instance);
int FUN_00536d70();


undefined4 FUN_00533d50(void)

{
  struct {
    char *slot2;
    char *slot1;
    char *slot0;
    HSZ hsz1;
  } s;
  
  FUN_00509e50(0x7f02);
  DAT_0054b97c = LoadLibraryA(s_NDDEAPI_DLL_0071c8e8);
  if (DAT_0054b97c == (HMODULE)0x0) {
    FUN_00509e50(0x7f00);
    LoadStringA(DAT_006f7348,0x3e88,&DAT_006dace0,0xff);
    s.slot0 = &DAT_006dace0;
    MessageBoxA((HWND)0x0,s.slot0,s_Grand_Prix_Manager_2_00715030,0);
    return 0;
  }
  DAT_005424ec = DAT_0057b2c0;
  DAT_005425bc = DAT_005424ec;
  DAT_005488f8 = DAT_0057b2c4;
  DAT_0071c8cc = 0;
  _DAT_0054cb58 = 0;
  DAT_005498d8 = _DAT_0054cb58;
  DAT_0071c800 = 1;
  FUN_00536d70();
  LoadStringA(DAT_005488f8,0x3b55,&DAT_0054cb10,0x40);
  LoadStringA(DAT_005488f8,0x3b56,&DAT_0054ce80,0xff);
  LoadStringA(DAT_005488f8,0x3b57,&DAT_0054ba60,0xff);
  if (FUN_00534e70(DAT_005425bc,&DAT_0054cb10,s_Grand_Prix_Manager_2_00715030,&DAT_0054ce80) == 0) {
    FUN_00509e50(0x7f00);
    LoadStringA(DAT_006f7348,0x3e89,&DAT_006dace0,0xff);
    s.slot1 = &DAT_006dace0;
    MessageBoxA(DAT_005425bc,s.slot1,s_Grand_Prix_Manager_2_00715030,0x10);
    return 0;
  }
  if (DdeInitializeA(&DAT_0071c8dc,(void *)FUN_00534030,0x9000,0) != 0) {
    FUN_00509e50(0x7f00);
    LoadStringA(DAT_006f7348,0x3e8a,&DAT_006dace0,0xff);
    s.slot2 = &DAT_006dace0;
    MessageBoxA(DAT_005425bc,s.slot2,s_Grand_Prix_Manager_2_00715030,0x10);
    return 0;
  }
  FUN_00535c10(DAT_0071c8dc);
  s.hsz1 = DdeCreateStringHandleA(DAT_0071c8dc,s_Grand_Prix_Manager_2_00715030,0);
  DdeNameService(DAT_0071c8dc,s.hsz1,(HSZ)0x0,1);
  DdeFreeStringHandle(DAT_0071c8dc,s.hsz1);
  GetComputerNameA(&DAT_0054cb90,(LPDWORD)&DAT_0071c8c8);
  FUN_00509e50(0x7f00);
  return 1;
}
