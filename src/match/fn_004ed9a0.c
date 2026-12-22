// MATCH: partial (masked 95.7%, 8 differ)
// Oracle function at virtual address 0x004ed9a0. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int FUN_004ee560();
extern int FUN_004ee590();
extern int FUN_004ee650(int, int, short, int);

void FUN_004ed9a0(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_20;
    int local_1c;
    int local_18;
    short local_14;
    char pad_1[2];
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = DAT_005b08d0 + DAT_005b04b0 - 1;
  _f.local_c = param_1;
  _f.local_14 = *(short *)(_f.local_c);
  _f.local_c += 2;
  for (_f.local_18 = DAT_005b08d4; ; _f.local_18 -= (short)_f.local_4) {
LAB_004ed9e6:
    ;
    *(short *)&_f.local_4 = *(short *)(_f.local_c);
    _f.local_c += 2;
    if ((short)_f.local_4 >= 0) {
      goto LAB_004eda67;
    }
    if (((unsigned short)_f.local_4 & 0x4000) == 0) {
      goto LAB_004eda1b;
    }
  }
LAB_004eda1b:
  ;
  FUN_004ee560((short)_f.local_4, _f.local_8, _f.local_18);
  *(short *)&_f.local_4 = *(short *)(_f.local_c);
  _f.local_c += 2;
  if ((short)_f.local_4 == 0) {
    _f.local_18++;
    _f.local_14--;
    if (_f.local_14 > 0) {
      goto LAB_004ed9e6;
    }
  }
  else {
LAB_004eda67:
    ;
    _f.local_10 = DAT_005b04b0;
    while (1) {
      while (1) {
        _f.local_10 += *(unsigned char *)(_f.local_c);
        _f.local_c++;
        _f.local_1c = *(char *)(_f.local_c);
        _f.local_c++;
        if ((_f.local_1c += _f.local_1c) < 0) {
          goto LAB_004edaed;
        }
        FUN_004ee590(_f.local_10, _f.local_18, _f.local_c, _f.local_1c);
        _f.local_10 += _f.local_1c;
        _f.local_c += _f.local_1c;
        (*(short *)&_f.local_4)--;
        if ((short)_f.local_4 == 0) {
          goto LAB_004edad0;
        }
      }
LAB_004edad0:
      ;
      _f.local_18++;
      _f.local_14--;
      if (_f.local_14 > 0) {
        goto LAB_004ed9e6;
      }
      goto LAB_004edb50;
LAB_004edaed:
      ;
      _f.local_1c = -_f.local_1c;
      _f.local_20 = _f.local_c;
      _f.local_c += 2;
      FUN_004ee650(_f.local_10, _f.local_18, *(short *)(_f.local_20), _f.local_1c >> 1);
      _f.local_10 += _f.local_1c;
      (*(short *)&_f.local_4)--;
      if ((short)_f.local_4 == 0) {
        goto LAB_004edb38;
      }
    }
LAB_004edb38:
    ;
    _f.local_18++;
    _f.local_14--;
    if (_f.local_14 > 0) {
      goto LAB_004ed9e6;
    }
  }
LAB_004edb50:
  ;
  return;
}
