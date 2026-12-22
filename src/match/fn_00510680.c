// MATCH: partial (masked 99.1%, 6 differ)
// Oracle function at virtual address 0x00510680. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_00638ba8;
extern unsigned char DAT_00645dda;
extern short DAT_0064745c;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern int DAT_0067dbd0;
extern char DAT_0069cbb0[];
extern int FUN_004a0930();
extern int FUN_00522da0();

void FUN_00510680(void)
{
#pragma pack(push, 1)
  struct {
    int local_208;
    int local_204;
    int local_200;
    int local_1fc;
    int local_1f8;
    char local_1f4[4];
    char local_1f0[152];
    int local_158;
    char local_154[4];
    char local_150[152];
    int local_b8;
    int local_b4;
    int local_b0;
    int local_ac;
    int local_a8;
    int local_a4;
    char local_a0[4];
    char local_9c[152];
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_200 = 0;
  _f.local_a4 = 0;
  _f.local_158 = 0;
  for (_f.local_200 = 0; _f.local_200 < 0x27; _f.local_200++) {
    *(int *)(_f.local_1f4 + _f.local_200 * 4) = _f.local_200;
    if (!(*(unsigned char *)(_f.local_200 * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(_f.local_200 * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0)) {
      *(int *)(_f.local_154 + _f.local_200 * 4) = -3;
      *(int *)(_f.local_a0 + _f.local_200 * 4) = -3;
    }
    else {
      _f.local_158++;
      *(int *)(_f.local_154 + _f.local_200 * 4) = *(short *)(DAT_00651258 + ((&_f.local_200)[0] + 0) * 0xe) * 0x1770 + *(short *)(DAT_0065125a + ((&_f.local_200)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651256 + _f.local_200 * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + _f.local_200 * 0xe) / 0x64;
      *(int *)(_f.local_a0 + _f.local_200 * 4) = *(short *)(DAT_00651254 + _f.local_200 * 0xe);
    }
  }
  for (_f.local_200 = 0; _f.local_200 < 0x26; _f.local_200++) {
    for (_f.local_208 = 0; _f.local_208 < 0x26; _f.local_208++) {
      if (*(int *)(_f.local_9c + _f.local_208 * 4) > *(int *)(_f.local_a0 + _f.local_208 * 4)) {
        _f.local_1fc = *(int *)(_f.local_150 + _f.local_208 * 4);
        *(int *)(_f.local_150 + _f.local_208 * 4) = *(int *)(_f.local_154 + _f.local_208 * 4);
        *(int *)(_f.local_154 + _f.local_208 * 4) = _f.local_1fc;
        _f.local_b0 = *(int *)(_f.local_9c + _f.local_208 * 4);
        *(int *)(_f.local_9c + _f.local_208 * 4) = *(int *)(_f.local_a0 + _f.local_208 * 4);
        *(int *)(_f.local_a0 + _f.local_208 * 4) = _f.local_b0;
        _f.local_b0 = *(int *)(_f.local_1f0 + _f.local_208 * 4);
        *(int *)(_f.local_1f0 + _f.local_208 * 4) = *(int *)(_f.local_1f4 + _f.local_208 * 4);
        *(int *)(_f.local_1f4 + _f.local_208 * 4) = _f.local_b0;
        continue;
      }
      if (*(int *)(_f.local_9c + _f.local_208 * 4) == *(int *)(_f.local_a0 + _f.local_208 * 4) && *(int *)(_f.local_150 + ((&_f.local_208)[0] + 0) * 4) < *(int *)(_f.local_154 + _f.local_208 * 4)) {
        _f.local_1fc = *(int *)(_f.local_150 + _f.local_208 * 4);
        *(int *)(_f.local_150 + _f.local_208 * 4) = *(int *)(_f.local_154 + _f.local_208 * 4);
        *(int *)(_f.local_154 + _f.local_208 * 4) = _f.local_1fc;
        _f.local_b0 = *(int *)(_f.local_9c + _f.local_208 * 4);
        *(int *)(_f.local_9c + _f.local_208 * 4) = *(int *)(_f.local_a0 + _f.local_208 * 4);
        *(int *)(_f.local_a0 + _f.local_208 * 4) = _f.local_b0;
        _f.local_b0 = *(int *)(_f.local_1f0 + _f.local_208 * 4);
        *(int *)(_f.local_1f0 + _f.local_208 * 4) = *(int *)(_f.local_1f4 + _f.local_208 * 4);
        *(int *)(_f.local_1f4 + _f.local_208 * 4) = _f.local_b0;
        continue;
      }
    }
  }
  _f.local_a8 = ((short (*)[7])DAT_00651258)[DAT_0064745c][0] * 0x1770 + *(short *)(DAT_0065125a + ((&DAT_0064745c)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651256 + ((&DAT_0064745c)[0] + 0) * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + DAT_0064745c * 0xe) / 0x64;
  DAT_00645dda = (char)_f.local_158;
  for (_f.local_204 = 0; _f.local_204 < 0x27; _f.local_204++) {
    *(short *)(_f.local_204 * 0x606 + DAT_00638ba8 + 0xc) = 0x1a;
  }
  for (_f.local_204 = 0; DAT_00645dda > _f.local_204; _f.local_204++) {
    _f.local_b8 = *(int *)(_f.local_1f4 + _f.local_204 * 4);
    *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0xc) = _f.local_204;
    *(short *)(DAT_00651250 + _f.local_b8 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x22);
    *(short *)(DAT_00651252 + _f.local_b8 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x24);
    if (*(short *)(DAT_00651254 + DAT_0064745c * 0xe) - 1 <= *(short *)(DAT_00651254 + _f.local_b8 * 0xe) && _f.local_204 != 0) {
      _f.local_b4 = FUN_004a0930(_f.local_b8, DAT_0064745c) * DAT_0067dbd0;
      *(unsigned int *)&_f.local_b4 >>= 1;
      _f.local_1f8 = (unsigned int)_f.local_b4 / 0x8ca0;
      _f.local_b4 -= _f.local_1f8 * 0x8ca0;
      _f.local_4 = (unsigned int)_f.local_b4 / 0x258;
      _f.local_b4 -= _f.local_4 * 0x258;
      _f.local_ac = _f.local_b4;
      *(short *)(DAT_0065125c + _f.local_b8 * 0xe) = *(short *)(DAT_0065125c + DAT_0064745c * 0xe);
      *(short *)(DAT_0065125a + _f.local_b8 * 0xe) = *(short *)(DAT_0065125a + DAT_0064745c * 0xe);
      *(short *)(DAT_00651258 + _f.local_b8 * 0xe) = *(short *)(DAT_00651258 + DAT_0064745c * 0xe);
      *(short *)(DAT_00651256 + _f.local_b8 * 0xe) = *(short *)(DAT_00651256 + DAT_0064745c * 0xe);
      *(short *)(DAT_0065125c + _f.local_b8 * 0xe) = *(short *)(DAT_0065125c + _f.local_b8 * 0xe) + _f.local_ac;
      if (*(short *)(DAT_0065125c + _f.local_b8 * 0xe) >= 0x3e8) {
        *(short *)(DAT_0065125c + _f.local_b8 * 0xe) = *(short *)(DAT_0065125c + _f.local_b8 * 0xe) - 0x3e8;
        (*(short *)(DAT_0065125a + _f.local_b8 * 0xe))++;
      }
      *(short *)(DAT_0065125a + _f.local_b8 * 0xe) = *(short *)(DAT_0065125a + _f.local_b8 * 0xe) + _f.local_4;
      if (*(short *)(DAT_0065125a + _f.local_b8 * 0xe) >= 0x3c) {
        *(short *)(DAT_0065125a + _f.local_b8 * 0xe) = *(short *)(DAT_0065125a + _f.local_b8 * 0xe) - 0x3c;
        (*(short *)(DAT_00651258 + _f.local_b8 * 0xe))++;
      }
      *(short *)(DAT_00651258 + _f.local_b8 * 0xe) = *(short *)(DAT_00651258 + _f.local_b8 * 0xe) + _f.local_1f8;
      if (*(short *)(DAT_00651258 + _f.local_b8 * 0xe) >= 0x3c) {
        *(short *)(DAT_00651258 + _f.local_b8 * 0xe) = *(short *)(DAT_00651258 + _f.local_b8 * 0xe) - 0x3c;
        (*(short *)(DAT_00651256 + _f.local_b8 * 0xe))++;
      }
      *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ea) = *(short *)(DAT_00651256 + _f.local_b8 * 0xe);
      *(short *)(DAT_0066dc46 + _f.local_204 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ea);
      *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ec) = *(short *)(DAT_00651258 + _f.local_b8 * 0xe);
      *(short *)(DAT_0066dc48 + _f.local_204 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ec);
      *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ee) = *(short *)(DAT_0065125a + _f.local_b8 * 0xe);
      *(short *)(DAT_0066dc4a + _f.local_204 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ee);
      *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4f0) = *(short *)(DAT_0065125c + _f.local_b8 * 0xe);
      *(short *)(DAT_0066dc4c + _f.local_204 * 0xe) = *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4f0);
    }
    FUN_00522da0((int)DAT_0069cbb0, _f.local_b8, *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x4f0), *(unsigned char *)(_f.local_b8 * 0x606 + DAT_00638ba8 + 0x21));
  }
}
