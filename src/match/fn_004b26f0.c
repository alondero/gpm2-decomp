// MATCH: exact
// Oracle function at virtual address 0x004b26f0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define _unlink _unlink_hidden
#include <windows.h>
#undef _unlink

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

extern unsigned char DAT_0061b340;
extern unsigned char DAT_00629da0;
int FUN_004b2b00(void);
int _unlink();

undefined4 FUN_004b26f0(LPCSTR param_1,LPCSTR param_2)

{
  struct frame {
    HFILE input;
    UINT read_count;
    CHAR end_marker[4];
    UINT write_count;
    uint compressed_size;
    int failed;
    undefined2 size_word[2];
    CHAR start_marker[4];
    HFILE output;
  } f;
  
  f.end_marker[0] = 'Z';
  f.start_marker[0] = 'X';
  f.failed = 0;
  f.input = _lopen(param_1,0x10);
  f.output = _lcreat(param_2,0);
  if ((f.input == -1) || (f.output == -1)) {
    _lclose(f.output);
    _lclose(f.input);
    return 0;
  }
  f.read_count = 0;
    do {
      f.read_count = _lread(f.input,&DAT_0061b340,50000);
      f.compressed_size = FUN_004b2b00();
      if (50000 < f.compressed_size) {
        f.compressed_size = 50000;
      }
      f.write_count = _lwrite(f.output,f.start_marker,1);
      if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
        f.failed = 1;
      }
      else {
        f.size_word[0] = (undefined2)f.compressed_size;
        f.write_count = _lwrite(f.output,(LPCCH)f.size_word,2);
        if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
          f.failed = 1;
        }
        else {
          f.write_count = _lwrite(f.output,&DAT_00629da0,f.compressed_size);
          if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
            f.failed = 1;
          }
        }
      }
    } while ((f.read_count == 50000) && (f.failed == 0));
    if (f.failed == 0) {
      _lwrite(f.output,f.end_marker,1);
    }
    _lclose(f.output);
    _lclose(f.input);
    if (f.failed != 0) {
      _unlink(param_2);
      return 0;
    }
    return 1;
}
