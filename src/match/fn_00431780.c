// MATCH: exact
// Oracle function at virtual address 0x00431780. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_006909e8;
extern int DAT_006909ec;
extern int DAT_006909f0;
extern int DAT_006909f4;
extern char DAT_0069def2[];
extern char DAT_0069def4[];

void FUN_00431780(void)
{
#pragma pack(push, 1)
  struct {
    int local_14;
    int local_10;
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_14 = 0;
  _f.local_8 = 0x2710;
  _f.local_10 = 0;
  _f.local_4 = 0x2710;
  _f.local_c = 0;
  for (; _f.local_14 < 0x10; _f.local_14++) {
    _f.local_10 = *(short *)(DAT_0069def2 + (_f.local_14 << 5)) > _f.local_10 ? *(short *)(DAT_0069def2 + (_f.local_14 << 5)) : _f.local_10;
    _f.local_8 = *(short *)(DAT_0069def2 + (_f.local_14 << 5)) < _f.local_8 ? *(short *)(DAT_0069def2 + (_f.local_14 << 5)) : _f.local_8;
    _f.local_c = *(short *)(DAT_0069def4 + (_f.local_14 << 5)) > _f.local_c ? *(short *)(DAT_0069def4 + (_f.local_14 << 5)) : _f.local_c;
    _f.local_4 = *(short *)(DAT_0069def4 + (_f.local_14 << 5)) < _f.local_4 ? *(short *)(DAT_0069def4 + (_f.local_14 << 5)) : _f.local_4;
  }
  DAT_006909f4 = _f.local_8;
  DAT_006909e8 = _f.local_10 - _f.local_8;
  DAT_006909ec = _f.local_4;
  DAT_006909f0 = _f.local_c - _f.local_4;
}
