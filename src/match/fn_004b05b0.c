// MATCH: exact
// Oracle function at virtual address 0x004b05b0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_0066d26a;
extern char DAT_006adb22;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
undefined4 FUN_0044d760(undefined4 param_1,char *param_2,char *param_3,uint param_4);

undefined4 FUN_004b05b0(HFILE param_1)

{
  int local_10;
  uint local_c;
  int local_8;
  int ii;
  int vv;
  
  _lread(param_1,&local_8,4);
  _lread(param_1,&local_c,4);
  if ((*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8) != local_8) ||
     ((byte)(&DAT_006adb22)[*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] !=
      local_c)) {
    LoadStringA(DAT_006f7348,0x17b6,&DAT_006dace0,0xff);
    vv = (int)&DAT_006dace0;
    LoadStringA(DAT_006f7348,0x17b5,&DAT_006dace0,0xff);
    local_10 = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c,local_10,vv,0x30);
    return 1;
  }
  for (ii = 0; ii < DAT_0066d26a; ii = ii + 1) {
    if ((*(short *)(ii * 0x606 + 0x24 + DAT_00638ba8) == local_8) &&
       ((byte)(&DAT_006adb22)[*(short *)(ii * 0x606 + 0x22 + DAT_00638ba8) * 0xae] ==
        local_c)) {
      _lread(param_1,(LPVOID)(ii * 0x606 + DAT_00638ba8 + 0x19a),0x118);
      _lread(param_1,(LPVOID)(ii * 0x606 + DAT_00638ba8 + 0x3ca),0x118);
      return 1;
    }
  }
  return 1;
}
