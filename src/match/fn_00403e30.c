// MATCH: exact
// Oracle function at virtual address 0x00403e30. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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


undefined4 FUN_00403e30(undefined1 param_1)

{
  undefined4 local_8;
  
  local_8 = 0;
  switch(param_1) {
  case 0x21:
  case 0x2c:
  case 0x2e:
  case 0x3a:
  case 0x3b:
  case 0x49:
  case 0x69:
  case 0x6c:
  case 0xec:
  case 0xed:
  case 0xee:
  case 0xef:
    local_8 = 5;
    break;
  case 0x60:
    local_8 = 6;
    break;
  case 0x5b:
  case 0x5d:
  case 0x6a:
    local_8 = 7;
    break;
  case 0x22:
  case 0x28:
  case 0x29:
    local_8 = 8;
    break;
  case 0x2f:
  case 0x31:
  case 0x5c:
  case 0x66:
  case 0x72:
  case 0x74:
    local_8 = 9;
    break;
  case 0x2a:
    local_8 = 0xb;
    break;
  case 0x2d:
    local_8 = 0xc;
    break;
  case 0x38:
  case 0x46:
  case 0x4a:
  case 0x5f:
  case 0x68:
  case 0x6e:
  case 0x73:
  case 0x75:
  case 0x7a:
  case 0xf1:
  case 0xf9:
  case 0xfa:
  case 0xfb:
  case 0xfc:
    local_8 = 0xd;
    break;
  case 0x24:
  case 0x30:
  case 0x32:
  case 0x33:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x39:
  case 0x3f:
  case 0x4c:
  case 0x61:
  case 0x62:
  case 0x63:
  case 0x64:
  case 0x65:
  case 0x67:
  case 0x6b:
  case 0x70:
  case 0x71:
  case 0xbf:
  case 0xe7:
  case 0xe8:
  case 0xe9:
  case 0xea:
  case 0xeb:
    local_8 = 0xe;
    break;
  case 0x2b:
  case 0x34:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x45:
  case 0x50:
  case 0x53:
  case 0x54:
  case 0x5a:
  case 0x5e:
  case 0x6f:
  case 0x76:
  case 0x78:
  case 0x79:
  case 0xc9:
  case 0xd7:
  case 0xf2:
  case 0xf3:
  case 0xf4:
  case 0xf6:
  case 0xf8:
  case 0xff:
    local_8 = 0xf;
    break;
  case 0x26:
  case 0x42:
  case 0x48:
  case 0x52:
  case 0x55:
  case 0xd1:
  case 0xe0:
  case 0xe1:
  case 0xe5:
  case 0x10a:
  case 0x120:
    local_8 = 0x11;
    break;
  case 0xdc:
    local_8 = 0x10;
    break;
  case 0x43:
  case 0x44:
  case 0x4b:
  case 0x4e:
  case 0x56:
  case 0x58:
  case 0xc7:
    local_8 = 0x11;
    break;
  case 0x47:
  case 0x59:
    local_8 = 0x12;
    break;
  case 0x23:
  case 0x41:
  case 0x4f:
  case 0x51:
  case 0xc0:
  case 0xc1:
  case 0xc2:
  case 0xc3:
  case 0xc4:
  case 0xc5:
  case 0xd6:
  case 0xd8:
    local_8 = 0x13;
    break;
  case 0x4d:
    local_8 = 0x14;
    break;
  case 0x6d:
  case 0x77:
  case 0xe6:
    local_8 = 0x15;
    break;
  case 0x25:
    local_8 = 0x17;
    break;
  case 0x40:
    local_8 = 0x18;
    break;
  case 0x57:
  case 0xc6:
    local_8 = 0x19;
    break;
  default:
    local_8 = 0xc;
    break;
  }
  return local_8 + 1;
}

