// MATCH: exact
// Oracle function at virtual address 0x00475610. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069f4e0[];
extern char DAT_0069f4ec[];
extern short DAT_006dc7e0;

int FUN_00475610(void)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_4 = (unsigned int)(*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) - *(int *)(DAT_0069f4e0 + DAT_006dc7e0 * 0xe78)) >> 2;
  if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) < *(int *)(DAT_0069f4e0 + DAT_006dc7e0 * 0xe78)) {
    _f.local_4 = 0;
  }
  else {
    _f.local_4 = _f.local_4 / 0x3e8 * 0x3e8;
    _f.local_4 -= *(int *)(DAT_0069f4e0 + DAT_006dc7e0 * 0xe78);
    if (_f.local_4 < 1) {
      _f.local_4 = 0;
    }
  }
  return _f.local_4;
}
