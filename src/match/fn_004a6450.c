// MATCH: exact
// Oracle function at virtual address 0x004a6450. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define memchr memchr_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memchr
#undef sprintf
#undef strcpy
#undef strlen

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

extern unsigned char DAT_00718b64;
extern char s__s_c_s_00718b68[];
int memchr();
int sprintf();
int strcpy();
int strlen();

void FUN_004a6450(char param_1,char *param_2,char *param_3,undefined4 param_4)

{
  struct {
    byte len;
    byte padL1;
    byte padL2;
    byte padL3;
    char buf[20];
    void *scan;
    byte zero;
    byte padZ1;
    byte padZ2;
    byte padZ3;
    unsigned char count;
    byte padC1;
    byte padC2;
    byte padC3;
  } s;
  
  s.scan = memchr(s.buf,0,100);
  s.zero = 0;
  sprintf(s.buf,&DAT_00718b64,param_4);
  s.len = (byte)strlen(s.buf);
  s.count = (byte)((s.len - 1) / 3);
  if (0 < s.count) {
    s.buf[(uint)(s.len + 0) + (uint)s.count] = '\0';
    while (0 < s.count) {
      s.len--;
      s.buf[(uint)(s.len + 0) + (uint)s.count] = s.buf[s.len];
      s.len--;
      s.buf[(uint)(s.len + 0) + (uint)s.count] = s.buf[s.len];
      s.len--;
      s.buf[(uint)(s.len + 0) + (uint)s.count] = s.buf[s.len];
      s.count--;
      s.buf[(uint)(s.len + 0) + (uint)s.count] = ',';
    }
  }
  if (*param_3 == '~') {
    strcpy(param_2,s.buf);
  }
  else {
    sprintf(param_2,s__s_c_s_00718b68,param_3,(int)param_1,s.buf);
  }
}
