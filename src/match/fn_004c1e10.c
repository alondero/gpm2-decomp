// MATCH: partial (masked 49.0%, 518 differ)
// Oracle function at virtual address 0x004c1e10. Written by tools/match_decomp.py from the oracle's instructions.

extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f050[];
extern char DAT_0069f05a[];
extern char DAT_0069f05e[];
extern char DAT_0069f062[];
extern char DAT_0069f0c6[];
extern char DAT_0069f0ca[];
extern char DAT_0069f0ce[];
extern char DAT_006b3d40[];
struct block_8 { char bytes[8]; };
extern int FUN_00441650();
extern struct block_8 FUN_004c2d30();
extern int FUN_004d14f0();
extern int FUN_004de2e0();
extern int rand();

void FUN_004c1e10(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_ec;
    int local_e8;
    int local_e4;
    int local_e0;
    short local_dc;
    short local_da;
    short local_d8;
    char pad_1[2];
    int local_d4;
    int local_d0;
    int local_cc;
    int local_c8;
    int local_c4;
    int local_c0;
    int local_bc;
    int local_b8;
    int local_b4;
    int local_b0;
    int local_ac;
    int local_a8;
    int local_a4;
    int local_a0;
    int local_9c;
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
    int local_6c;
    int local_68;
    int local_64;
    int local_60;
    int local_5c;
    int local_58;
    int local_54;
    int local_50;
    char local_4c[40];
    int local_24;
    int local_20;
    int local_1c;
    int local_18;
    int local_14;
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_70 = 0x3e8;
  _f.local_6c = 0x3e8;
  _f.local_68 = 0x6d6;
  _f.local_64 = 0x177;
  _f.local_60 = 0x1f4;
  _f.local_5c = 0x2ee;
  _f.local_58 = 0x2ee;
  _f.local_54 = 0x258;
  _f.local_50 = 0x384;
  _f.local_a4 = 0x384;
  _f.local_a0 = 0x384;
  _f.local_9c = 0x384;
  _f.local_98 = 0x96;
  _f.local_94 = 0x46;
  _f.local_90 = 0x50;
  _f.local_8c = 0x50;
  _f.local_88 = 0x46;
  _f.local_84 = 0x64;
  _f.local_d0 = 0xa;
  _f.local_cc = 0xa;
  _f.local_c8 = 0xa;
  _f.local_c4 = 0xa;
  _f.local_c0 = 0xa;
  _f.local_bc = 0xa;
  _f.local_b8 = 0xa;
  _f.local_b4 = 0xa;
  _f.local_b0 = 0xa;
  _f.local_ac = 0xa;
  _f.local_a8 = 0xa;
  _f.local_4 = 0;
  _f.local_24 = 0;
  for (_f.local_d4 = 0; _f.local_d4 < 9; _f.local_d4++) {
    *(int *)(_f.local_4c + _f.local_d4 * 4) = *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa;
    if (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) < 0x64) {
      *(struct block_8 *)&_f.local_dc = FUN_004c2d30(param_1, _f.local_d4);
      _f.local_7c = _f.local_dc;
      _f.local_10 = _f.local_7c;
      _f.local_18 = _f.local_d8;
      _f.local_78 = _f.local_18;
      _f.local_20 = _f.local_da;
      _f.local_8 = _f.local_20;
      if (DAT_0069cf0c - 1 == DAT_0069eb24) {
        _f.local_18 <<= 2;
        _f.local_7c <<= 2;
        _f.local_20 <<= 2;
      }
      if (FUN_004d14f0(param_1) != 0) {
        _f.local_18 = _f.local_18 * 0x69;
        _f.local_7c = _f.local_7c * 0x69;
        _f.local_20 = _f.local_20 * 0x69;
        _f.local_18 = (unsigned int)_f.local_18 / 0x64;
        _f.local_7c = (unsigned int)_f.local_7c / 0x64;
        _f.local_20 = (unsigned int)_f.local_20 / 0x64;
      }
      _f.local_14 = *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa * *(int *)((char *)&_f.local_a4 + _f.local_d4 * 4) + *(int *)((char *)&_f.local_70 + _f.local_d4 * 4);
      *(unsigned int *)&_f.local_14 >>= 2;
      _f.local_74 = *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78);
      while (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa * 0xa + 0xa > _f.local_74) {
        _f.local_80 = *(int *)((char *)&_f.local_d0 + _f.local_74 / 0xa * 4);
        _f.local_74 += _f.local_80;
        _f.local_24++;
        if (_f.local_24 > 0xa) {
          break;
        }
      }
      if (_f.local_24 != 0) {
        _f.local_14 = _f.local_14 * _f.local_24;
      }
      *(int *)(DAT_0069f0c6 + _f.local_d4 * 0xc + param_1 * 0xe78) = _f.local_14;
      *(int *)(DAT_0069f0ca + _f.local_d4 * 0xc + param_1 * 0xe78) = _f.local_14;
      *(int *)(DAT_0069f0ce + _f.local_d4 * 0xc + param_1 * 0xe78) = _f.local_14;
      if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14) {
        *(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) += _f.local_7c;
      }
      if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) >= (unsigned int)_f.local_14 >> 1) {
        if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14) {
          *(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) += _f.local_18;
        }
        if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) >= (unsigned int)_f.local_14 >> 1) {
          if ((unsigned int)*(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) < (unsigned int)_f.local_14 >> 2) {
            *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) += _f.local_20;
          }
          if (((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14 || (unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14) && (unsigned int)*(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) >= (unsigned int)(_f.local_14 * 0x5a) / 0x190) {
            *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) = (unsigned int)(_f.local_14 * 0x5a) / 0x190;
          }
        }
      }
      _f.local_c = 0;
      if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) >= _f.local_14) {
        _f.local_c |= 1;
      }
      else {
        _f.local_c |= 2;
      }
      if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) >= (unsigned int)_f.local_14 >> 1) {
        if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) >= _f.local_14) {
          _f.local_c |= 4;
        }
        else {
          if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) > 0) {
            _f.local_c |= 8;
          }
          else {
            _f.local_c |= 0x10;
          }
        }
      }
      if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) >= _f.local_14 && (unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) >= _f.local_14 && (unsigned int)*(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) >= (unsigned int)_f.local_14 >> 2) {
        *(char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) = *(unsigned char *)((char *)&_f.local_d0 + *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa * 4) + *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78);
        if (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa != *(int *)(_f.local_4c + _f.local_d4 * 4)) {
          _f.local_c |= 0x20;
          *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) = 0;
          *(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) = *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78);
          *(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) = *(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78);
          if (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) >= 0x64) {
            *(short *)(DAT_0069eea0 + _f.local_d4 * 2 + param_1 * 0xe78) = 0;
            *(short *)(DAT_0069eeb8 + _f.local_d4 * 2 + param_1 * 0xe78) = 0;
            *(short *)(DAT_0069eed0 + _f.local_d4 * 2 + param_1 * 0xe78) = 0;
          }
        }
        else {
          _f.local_c |= 0x40;
        }
      }
      else {
        if ((unsigned int)*(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) > 0) {
          _f.local_c |= 0x40;
        }
      }
      _f.local_1c = 0;
      if ((~_f.local_c & 0x20) != 0) {
        _f.local_e0 = 0;
        _f.local_e8 = 0;
        _f.local_ec = 0;
        _f.local_e4 = _f.local_c;
        if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14) {
          if (_f.local_7c == 0) {
            _f.local_c |= 0x80;
          }
          else {
            _f.local_e0 = (unsigned int)(_f.local_14 - *(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78)) / _f.local_10;
          }
        }
        if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78) < _f.local_14) {
          if (_f.local_18 == 0) {
            _f.local_c |= 0x100;
          }
          else {
            _f.local_e8 = (unsigned int)(_f.local_14 - *(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78)) / _f.local_78;
          }
        }
        if ((unsigned int)*(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78) < (unsigned int)_f.local_14 >> 2) {
          if (_f.local_20 == 0) {
            _f.local_c |= 0x200;
          }
          else {
            _f.local_ec = (unsigned int)(((unsigned int)_f.local_14 >> 2) - *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78)) / _f.local_8;
          }
        }
        if (_f.local_c == _f.local_e4) {
          _f.local_1c = (_f.local_e8 >> 1 > _f.local_e0 >> 1 ? _f.local_e8 >> 1 : _f.local_e0 >> 1) + (_f.local_e8 >> 1 > _f.local_ec ? _f.local_e8 >> 1 : _f.local_ec) + (_f.local_e0 >> 1);
          switch (*(char *)(DAT_006b3d40 + FUN_00441650(param_1) * 0x4c)) {
          case 0:
          case 1:
            _f.local_1c = -3;
            break;
          case 2:
          case 3:
            if (DAT_0069eb24 < 6) {
              _f.local_1c = -2;
            }
            else {
              _f.local_1c = -1;
            }
            break;
          case 4:
          case 5:
            _f.local_1c += rand() * 0xa / 0x7fff - rand() * 5 / 0x7fff;
            break;
          case 6:
          case 7:
            _f.local_1c += rand() * 6 / 0x7fff - rand() * 3 / 0x7fff;
            break;
          }
        }
      }
      if (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) > 0x64) {
        *(char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) = 0x64;
      }
      if (*(short *)(DAT_0069eea0 + _f.local_d4 * 2 + param_1 * 0xe78) != 0 || *(short *)(DAT_0069eeb8 + _f.local_d4 * 2 + param_1 * 0xe78) != 0 || *(short *)(DAT_0069eed0 + _f.local_d4 * 2 + param_1 * 0xe78) != 0) {
        FUN_004de2e0(param_1, 0, 1, 0, _f.local_d4, _f.local_c, _f.local_1c, *(int *)(DAT_0069f05a + _f.local_d4 * 0xc + param_1 * 0xe78), *(int *)(DAT_0069f05e + _f.local_d4 * 0xc + param_1 * 0xe78), *(int *)(DAT_0069f062 + _f.local_d4 * 0xc + param_1 * 0xe78), _f.local_14, *(int *)((char *)&_f.local_d0 + *(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) / 0xa * 4), -1);
      }
    }
    if (*(unsigned char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) > 0x64) {
      *(char *)(DAT_0069f050 + _f.local_d4 + param_1 * 0xe78) = 0x64;
    }
  }
}
