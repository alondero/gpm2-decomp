// MATCH: exact
// Oracle function at virtual address 0x00404ba0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern char DAT_00404e79;

undefined4 FUN_00404ba0(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8 = 0;
  switch(param_1) {
  case 0x7c:
    local_8 = 3;
    break;
  case 0x21:
  case 0x28:
  case 0x29:
  case 0x2c:
  case 0x2e:
  case 0x3a:
  case 0x3b:
  case 0x69:
  case 0x6c:
  case 0xa1:
  case 0xa6:
  case 0xb7:
    local_8 = 4;
    break;
  case 0x20:
  case 0x2f:
  case 0x5b:
  case 0x5d:
  case 0x6a:
  case 0x7b:
  case 0x7d:
  case 0xaa:
  case 0xb0:
  case 0xb4:
  case 0xb9:
  case 0xba:
    local_8 = 5;
    break;
  case -83:
  case 0x2d:
  case 0x31:
  case 0x3d:
  case 0x3f:
  case 0x49:
  case 0x60:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0xa7:
  case 0xb2:
  case 0xb6:
  case 0xb8:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xe0:
  case 0xe1:
  case 0xe2:
  case 0xe3:
  case 0xe4:
  case 0xe5:
  case 0xec:
  case 0xed:
  case 0xee:
  case 0xef:
  case 0xf7:
    local_8 = 6;
    break;
  case -41:
  case 0x24:
  case 0x30:
  case 0x32:
  case 0x34:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3c:
  case 0x3e:
  case 0x4a:
  case 0x53:
  case 0x5f:
  case 0x61:
  case 0x67:
  case 0x6b:
  case 0x6f:
  case 0x71:
  case 0x79:
  case 0xac:
  case 0xb1:
  case 0xb5:
  case 0xde:
  case 0xf0:
  case 0xf2:
  case 0xf3:
  case 0xf4:
  case 0xf5:
  case 0xf6:
  case 0xf8:
  case 0xfd:
  case 0xff:
    local_8 = 8;
    break;
  case -93:
  case 0x23:
  case 0x26:
  case 0x41:
  case 0x42:
  case 0x45:
  case 0x46:
  case 0x48:
  case 0x4c:
  case 0x50:
  case 0x5a:
  case 0xab:
  case 0xbb:
  case 0xc0:
  case 0xc1:
  case 0xc2:
  case 0xc3:
  case 0xc4:
  case 0xc5:
  case 0xc8:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xd1:
  case 0xdf:
    local_8 = 9;
    break;
  case 0x43:
  case 0x44:
  case 0x4e:
  case 0x52:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x58:
  case 0x59:
  case 0x6d:
  case 0x77:
  case 0xa5:
  case 0xaf:
  case 0xc7:
  case 0xd0:
  case 0xd9:
  case 0xda:
  case 0xdb:
  case 0xdc:
  case 0xdd:
  case 0xe6:
    local_8 = 0xa;
    break;
  case 0x47:
  case 0x4b:
  case 0x4f:
  case 0x51:
  case 0xc6:
  case 0xd2:
  case 0xd3:
  case 0xd4:
  case 0xd5:
  case 0xd6:
  case 0xd8:
    local_8 = 0xb;
    break;
  case 0x25:
  case 0x40:
  case 0xa9:
  case 0xae:
  case 0xbc:
  case 0xbd:
    local_8 = 0xc;
    break;
  case 0x4d:
  case 0x57:
  case 0xbe:
    local_8 = 0xd;
    break;
  default:
    local_8 = 7;
    break;
  }
  return local_8;
}

