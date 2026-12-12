// MATCH: exact
// Oracle function at virtual address 0x004b1810. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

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

extern unsigned char DAT_0061b262;
extern unsigned char DAT_0061b26c;
extern unsigned char DAT_0061b26e;
extern unsigned char DAT_00638800;
extern unsigned char DAT_00638810;
extern unsigned char DAT_00638a32;
extern unsigned char DAT_00638a33;
extern unsigned char DAT_00638a40;
extern unsigned char DAT_00638b80;
extern unsigned char DAT_00638ba7;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_00638bb0;
extern unsigned char DAT_00638cf0;
extern unsigned char DAT_00645d00;
extern unsigned short DAT_00645d02;
extern unsigned char DAT_00645dac;
extern unsigned char DAT_00645db0;
extern unsigned char DAT_00645dd8;
extern unsigned char DAT_00645dda;
extern unsigned char DAT_00645de0;
extern unsigned char DAT_00645e10;
extern unsigned char DAT_00645e40;
extern unsigned char DAT_00645fc6;
extern unsigned char DAT_00645fc8;
extern unsigned char DAT_00645fca;
extern unsigned char DAT_0064604e;
extern unsigned char DAT_00646080;
extern unsigned char DAT_00646670;
extern unsigned char DAT_00647430;
extern unsigned char DAT_00647457;
extern unsigned char DAT_0064745a;
extern unsigned char DAT_0064745c;
extern unsigned char DAT_00647460;
extern unsigned char DAT_006510d0;
extern unsigned char DAT_006510d1;
extern unsigned char DAT_006510d2;
extern unsigned char DAT_00651110;
extern unsigned char DAT_00651240;
extern unsigned char DAT_00651250;
extern unsigned char DAT_00651474;
extern unsigned char DAT_006514ce;
extern unsigned char DAT_006514d0;
extern unsigned char DAT_006514e0;
extern unsigned char DAT_00651596;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515b0;
extern unsigned char DAT_00651b0c;
extern unsigned char DAT_00651b10;
extern unsigned char DAT_00651b20;
extern unsigned char DAT_00651b50;
extern unsigned char DAT_00651b78;
extern unsigned char DAT_006610f8;
extern unsigned char DAT_00661100;
extern unsigned char DAT_00661137;
extern unsigned char DAT_00661208;
extern unsigned char DAT_0066120a;
extern unsigned char DAT_00662c78;
extern unsigned char DAT_0066d1ac;
extern unsigned char DAT_0066d200;
extern unsigned char DAT_0066d24e;
extern unsigned char DAT_0066d250;
extern unsigned char DAT_0066d252;
extern unsigned char DAT_0066d260;
extern unsigned char DAT_0066d261;
extern unsigned char DAT_0066d262;
extern unsigned char DAT_0066d264;
extern unsigned char DAT_0066d266;
extern unsigned char DAT_0066d268;
extern unsigned char DAT_0066d26a;
extern unsigned char DAT_0066d26c;
extern unsigned char DAT_0066d3b0;
extern unsigned char DAT_0066d3b2;
extern unsigned char DAT_0066d3b6;
extern unsigned char DAT_0066d3bc;
extern unsigned char DAT_0066d3c0;
extern unsigned char DAT_0066d3cc;
extern unsigned char DAT_0066d3d0;
extern unsigned char DAT_0066d408;
extern unsigned char DAT_0066d40c;
extern unsigned char DAT_0066dc10;
extern unsigned char DAT_0066dc40;
extern unsigned char DAT_0066de70;
extern unsigned char DAT_0066e507;
extern unsigned char DAT_0066e508;
extern unsigned char DAT_0066e510;
extern unsigned char DAT_006789d0;
extern unsigned char DAT_0067d82c;
extern unsigned char DAT_0067d82e;
extern unsigned char DAT_0067d840;
extern unsigned char DAT_0067d9c6;
extern unsigned char DAT_0067db00;
extern unsigned char DAT_0067db2a;
extern unsigned char DAT_0067db2b;
extern unsigned char DAT_0067db2c;
extern unsigned char DAT_0067dbd0;
extern unsigned char DAT_0067dbd4;
extern unsigned char DAT_0067dbe0;
extern unsigned char DAT_00680f90;
extern unsigned char DAT_006907e0;
extern unsigned char DAT_0069cbb0;
extern unsigned char DAT_0069cf30;
extern unsigned char DAT_006b1ca0;
extern unsigned char DAT_006b3380;
extern unsigned char DAT_00718768;
extern unsigned char DAT_0071876c;
extern unsigned char DAT_00718778;
int FUN_004a7780(void);

void FUN_004b1810(HFILE param_1)

{
  uint local_c;
  undefined1 local_8 [4];
  
  DAT_0064604e = 0;
  _lread(param_1,local_8,2);
  _lread(param_1,local_8,2);
  FUN_004a7780();
  _lread(param_1,&local_c,2);
  _lread(param_1,DAT_00638ba8,local_c & 0xffff);
  _lread(param_1,&local_c,2);
  _lread(param_1,&DAT_006515b0,local_c & 0xffff);
  _lread(param_1,&DAT_006907e0,0x1f8);
  _lread(param_1,&DAT_00680f90,0x1f8);
  _lread(param_1,&DAT_0064745c,2);
  _lread(param_1,&DAT_0066d3b6,1);
  _lread(param_1,&DAT_00661137,1);
  _lread(param_1,&DAT_00651240,1);
  _lread(param_1,&DAT_00645d00,2);
  _lread(param_1,&DAT_0067db2c,2);
  _lread(param_1,&DAT_00638cf0,2);
  _lread(param_1,&DAT_00718778,2);
  _lread(param_1,&DAT_00662c78,2);
  _lread(param_1,&DAT_00651110,300);
  _lread(param_1,&DAT_0066dc40,0x222);
  _lread(param_1,&DAT_00651250,0x222);
  _lread(param_1,&DAT_00638810,0x222);
  _lread(param_1,&DAT_00646670,0xdb6);
  _lread(param_1,&DAT_0066dc10,0x27);
  _lread(param_1,&DAT_00647460,0x27);
  _lread(param_1,&DAT_00645de0,0x27);
  _lread(param_1,&DAT_00645fc6,2);
  _lread(param_1,&DAT_0067dbd0,4);
  _lread(param_1,&DAT_0066e508,2);
  _lread(param_1,&DAT_0066d200,0x4e);
  _lread(param_1,&DAT_00661137,1);
  _lread(param_1,&DAT_00638a40,0x138);
  _lread(param_1,&DAT_00651b50,0x27);
  _lread(param_1,&DAT_0067db2a,1);
  _lread(param_1,&DAT_00645dda,1);
  _lread(param_1,&DAT_0067d9c6,1);
  _lread(param_1,&DAT_0066d268,1);
  _lread(param_1,&DAT_00718768,1);
  _lread(param_1,&DAT_0071876c,1);
  _lread(param_1,&DAT_00651474,4);
  _lread(param_1,&DAT_0066d264,2);
  _lread(param_1,&DAT_0064745c,2);
  _lread(param_1,&DAT_0066d24e,2);
  _lread(param_1,&DAT_00638a32,1);
  _lread(param_1,&DAT_006514e0,0xb6);
  _lread(param_1,&DAT_0067dbd0,4);
  _lread(param_1,&DAT_00661208,2);
  _lread(param_1,&DAT_00646080,0x5e6);
  _lread(param_1,&DAT_0067dbd4,2);
  _lread(param_1,&DAT_00647430,0x27);
  _lread(param_1,&DAT_0066d3b2,1);
  _lread(param_1,&DAT_00645dd8,2);
  _lread(param_1,&DAT_006515a0,0x10);
  _lread(param_1,&DAT_00651b78,2);
  _lread(param_1,&DAT_0066d26c,2);
  _lread(param_1,&DAT_0066d408,2);
  _lread(param_1,&DAT_0067db2b,1);
  _lread(param_1,&DAT_0066d40c,4);
  _lread(param_1,&DAT_0061b26c,1);
  _lread(param_1,&DAT_006510d1,1);
  _lread(param_1,&DAT_00638a33,1);
  _lread(param_1,&DAT_0066d261,1);
  _lread(param_1,&DAT_006610f8,1);
  _lread(param_1,&DAT_00638bb0,0x140);
  _lread(param_1,&DAT_00651110,300);
  _lread(param_1,&DAT_00651240,1);
  _lread(param_1,&DAT_00646670,0xdb6);
  _lread(param_1,&DAT_0066d3cc,2);
  _lread(param_1,&DAT_0066d262,2);
  _lread(param_1,&DAT_006514ce,2);
  _lread(param_1,&DAT_0066d250,2);
  _lread(param_1,&DAT_0066d3d0,1);
  _lread(param_1,&DAT_00647457,1);
  _lread(param_1,&DAT_0066d260,1);
  _lread(param_1,&DAT_0067d82e,1);
  _lread(param_1,&DAT_00645fca,1);
  _lread(param_1,&DAT_0066d3bc,2);
  _lread(param_1,&DAT_0066d3b6,1);
  _lread(param_1,&DAT_006510d0,1);
  _lread(param_1,&DAT_0066de70,0x28);
  _lread(param_1,&DAT_0066d3c0,2);
  _lread(param_1,&DAT_0067d82c,2);
  _lread(param_1,&DAT_0066e507,1);
  _lread(param_1,&DAT_00651596,2);
  _lread(param_1,&DAT_00651b0c,2);
  _lread(param_1,&DAT_006510d2,2);
  _lread(param_1,&DAT_0064745a,2);
  _lread(param_1,&DAT_0066120a,2);
  _lread(param_1,&DAT_0066d266,2);
  _lread(param_1,&DAT_0066d1ac,2);
  _lread(param_1,&DAT_00661100,1);
  _lread(param_1,&DAT_0066d26a,2);
  _lread(param_1,&DAT_00651b10,0xe);
  _lread(param_1,&DAT_0069cbb0,0x30e);
  _lread(param_1,&DAT_006b1ca0,0x30e);
  _lread(param_1,&DAT_006b3380,0x30e);
  _lread(param_1,&DAT_0069cf30,0x30e);
  _lread(param_1,&DAT_0067d840,0x186);
  _lread(param_1,&DAT_00645e40,0x186);
  _lread(param_1,&DAT_006789d0,0x27);
  _lread(param_1,&DAT_00645db0,0x27);
  _lread(param_1,&DAT_00645e10,0x27);
  _lread(param_1,&DAT_00638b80,0x27);
  _lread(param_1,&DAT_00651b20,0x27);
  _lread(param_1,&DAT_0066e510,0x27);
  _lread(param_1,&DAT_0067db00,0x27);
  _lread(param_1,&DAT_0067dbe0,0x27);
  _lread(param_1,&DAT_0066d252,2);
  _lread(param_1,&DAT_00645d02,2);
  _lread(param_1,&DAT_006514d0,2);
  _lread(param_1,&DAT_00645dac,2);
  _lread(param_1,&DAT_0066d3b0,2);
  _lread(param_1,&DAT_00638800,2);
  _lread(param_1,&DAT_00645fc8,2);
  _lread(param_1,&DAT_0066e508,2);
  _lread(param_1,&DAT_00662c78,2);
  _lread(param_1,&DAT_00645d00,2);
  _lread(param_1,&DAT_00638cf0,2);
  _lread(param_1,&DAT_0067db2c,2);
  _lread(param_1,&DAT_00638ba7,1);
  _lread(param_1,&DAT_0061b26e,2);
  _lread(param_1,&DAT_0061b262,2);
  DAT_00645d02 = 0;
}
