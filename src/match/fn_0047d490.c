// MATCH: partial (masked 99.6%, 2 differ)
// Oracle function at virtual address 0x0047d490. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_0069c99c;
extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069ee10[];
extern char DAT_0069ee24[];
extern char DAT_0069ee74[];
extern char DAT_0069ee88[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007186a0[];
extern char DAT_007186a4[];
extern char DAT_007186a8[];
extern char DAT_007186ac[];
extern int FUN_004039a0();
extern int FUN_0044d6a0();
extern int FUN_004a61e0();
extern int FUN_004a63f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0047d490(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_98;
    int local_94;
    int local_90;
    int local_8c;
    int local_88;
    int local_84;
    int local_80;
    int local_7c;
    int local_78;
    int local_74;
    int local_70;
    char local_6c[100];
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = 0;
  _f.local_4 = 0;
  _f.local_74 = 0x11c;
  return;
  DAT_006dd4f8 = 0xdc;
  if (*(unsigned char *)(DAT_0069ee10 + DAT_0069c99c + DAT_006dc7e0 * 0xe78) == 0x1a) {
    LoadStringA(DAT_006f7348, 0x1fa8, (int)DAT_006dace0, 0xff);
    _f.local_78 = (int)DAT_006dace0;
    sprintf((int)_f.local_6c, _f.local_78, FUN_004a63f0((int)DAT_007186a0, *(int *)(DAT_0069ee24 + (DAT_0069c99c << 2) + DAT_006dc7e0 * 0xe78)));
    _f.local_74 += 0x10;
    FUN_004039a0((int)_f.local_6c, 0x137, _f.local_74, 0);
    LoadStringA(DAT_006f7348, 0x1faf, (int)DAT_006dace0, 0xff);
    _f.local_7c = (int)DAT_006dace0;
    sprintf((int)_f.local_6c, _f.local_7c, *(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78), *(unsigned char *)(DAT_0069ee74 + DAT_0069c99c + DAT_006dc7e0 * 0xe78));
    _f.local_74 += 0x1e;
    FUN_004039a0((int)_f.local_6c, 0x137, _f.local_74, 0);
  }
  else {
    DAT_006dd4f8 = 0xdc;
    _f.local_74 += 0x10;
    LoadStringA(DAT_006f7348, 0x18cb, (int)DAT_006dace0, 0xff);
    _f.local_80 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_80, 0x137, _f.local_74, 0);
    DAT_006dd4f8 = 0xb;
    _f.local_74 += 0x10;
    _f.local_70 = FUN_004a61e0((int)DAT_007186a4, *(int *)(DAT_0069ee24 + (DAT_0069c99c << 2) + DAT_006dc7e0 * 0xe78), 0x137, _f.local_74, 0);
    DAT_006dd4f8 = 0xdc;
    if (*(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78) == 1) {
      LoadStringA(DAT_006f7348, 0x18cc, (int)DAT_006dace0, 0xff);
      _f.local_84 = (int)DAT_006dace0;
      FUN_004039a0(_f.local_84, _f.local_70, _f.local_74, 0);
    }
    else {
      LoadStringA(DAT_006f7348, 0x18cd, (int)DAT_006dace0, 0xff);
      _f.local_88 = (int)DAT_006dace0;
      FUN_004039a0(_f.local_88, _f.local_70, _f.local_74, 0);
      DAT_006dd4f8 = 0xb;
      sprintf((int)_f.local_6c, (int)DAT_007186a8, *(unsigned char *)(DAT_0069ee88 + DAT_0069c99c + DAT_006dc7e0 * 0xe78));
      _f.local_74 += 0x10;
      _f.local_70 = FUN_004039a0((int)_f.local_6c, 0x137, _f.local_74, 0);
      DAT_006dd4f8 = 0xdc;
      LoadStringA(DAT_006f7348, 0x18ce, (int)DAT_006dace0, 0xff);
      _f.local_8c = (int)DAT_006dace0;
      FUN_004039a0(_f.local_8c, _f.local_70, _f.local_74, 0);
    }
  }
  _f.local_74 = 0x14c;
  for (; _f.local_8 < 0x14; _f.local_8++) {
    if (*(unsigned char *)(DAT_0069ee10 + _f.local_8 + DAT_006dc7e0 * 0xe78) < 0x1a && *(unsigned char *)(DAT_0069ee74 + _f.local_8 + DAT_006dc7e0 * 0xe78) + DAT_0069eb24 < DAT_0069cf0c) {
      _f.local_4 += (unsigned int)((int *)(DAT_0069ee24 + DAT_006dc7e0 * 0xe78))[_f.local_8] / *(unsigned char *)(DAT_0069ee88 + _f.local_8 + DAT_006dc7e0 * 0xe78) * *(unsigned char *)(DAT_0069ee74 + _f.local_8 + DAT_006dc7e0 * 0xe78);
    }
  }
  DAT_006dd4f8 = 0x64;
  _f.local_74 += 0x10;
  LoadStringA(DAT_006f7348, 0x18cf, (int)DAT_006dace0, 0xff);
  _f.local_90 = (int)DAT_006dace0;
  FUN_004039a0(_f.local_90, 0x137, _f.local_74, 0);
  DAT_006dd4f8 = 0xb;
  _f.local_74 += 0x10;
  _f.local_70 = FUN_004a61e0((int)DAT_007186ac, _f.local_4, 0x137, _f.local_74, 0);
  DAT_006dd4f8 = 0x64;
  LoadStringA(DAT_006f7348, 0x18d0, (int)DAT_006dace0, 0xff);
  _f.local_94 = (int)DAT_006dace0;
  FUN_004039a0(_f.local_94, _f.local_70, _f.local_74, 0);
  _f.local_74 += 0x10;
  LoadStringA(DAT_006f7348, 0x18d1, (int)DAT_006dace0, 0xff);
  _f.local_98 = (int)DAT_006dace0;
  FUN_004039a0(_f.local_98, 0x137, _f.local_74, 0);
  if (param_1 != 0) {
    FUN_0044d6a0(0x137, 0x12c, 0xaa, 0x5c);
  }
}
