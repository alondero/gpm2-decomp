// MATCH: partial (masked 99.9%, 0 differ)
// STUCK: while-test cmp order - equality canonicalisation fixes operand order independent of spelling; written as subtraction (99.0%) since it at least preserves oracle load order, but oracle emits cmp not sub
// Oracle function at virtual address 0x004b28a0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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
#define CONCAT22(a, b) (((unsigned int)(short)(a) << 16) | (short)(b))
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

extern unsigned char DAT_0061b340;
extern unsigned char DAT_00629da0;
uint FUN_004b2a00(void);

undefined4 FUN_004b28a0(LPCSTR param_1,LPCSTR param_2)

{
  struct {
    uint local_24;
    UINT local_20;
    int local_1c;
    unsigned short local_18;
    undefined1 pad_12[2];
    undefined1 local_14;
    undefined1 pad_11[3];
    int local_10;
    char local_c[4];
    HFILE local_8;
  } s;
  
  s.local_10 = 0;
  s.local_14 = 0x5a;
  s.local_c[0] = 'X';
  s.local_1c = _lopen(param_1,0x10);
  s.local_8 = _lcreat(param_2,0);
  if ((s.local_1c == -1) || (s.local_8 == -1)) {
    _lclose(s.local_8);
    _lclose(s.local_1c);
    return 0;
  }
  {
    do {
      _lread(s.local_1c,s.local_c,1);
      if (s.local_c[0] == 'Z') {
        break;
      }
      else if (s.local_c[0] == 'X') {
      _lread(s.local_1c,&s.local_24,2);
      *(unsigned short *)&s.local_18 = (unsigned short)_lread(s.local_1c,&DAT_0061b340,s.local_24 & 0xffff);
      s.local_20 = FUN_004b2a00();
      if (50000 < (int)s.local_20) {
        s.local_20 = 50000;
      }
      _lwrite(s.local_8,&DAT_00629da0,s.local_20);
      s.local_10 = s.local_20 + s.local_10;
      }
      else {
        _lclose(s.local_8);
        _lclose(s.local_1c);
        return 1;
      }
    } while (((&s.local_24)[0] & 0xffff) == (s.local_18 & 0xffff));
    _lclose(s.local_8);
    _lclose(s.local_1c);
    return 1;
  }
}
