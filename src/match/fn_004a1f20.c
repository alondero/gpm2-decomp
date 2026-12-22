// MATCH: exact
// Oracle function at virtual address 0x004a1f20. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_00638ba8;
extern short DAT_00645d00;

int FUN_004a1f20(int param_1, int param_2)
{
#pragma pack(push, 1)
  struct {
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_4 = DAT_00645d00;
  _f.local_8 = 0;
  _f.local_8 = param_2 * 3 + param_1;
  if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x8e || *(unsigned char *)(_f.local_8 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
    return DAT_00645d00;
  }
  else {
    return _f.local_8;
  }
  for (; _f.local_8 < 0x27; _f.local_8++) {
    if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 0x24) == param_2 && *(unsigned char *)(_f.local_8 * 0x606 + DAT_00638ba8 + 0x26) == param_1 && *(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) != 0x8e) {
      return _f.local_8;
    }
  }
  return _f.local_4;
}
