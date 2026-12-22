// MATCH: exact
// Oracle function at virtual address 0x004a7600. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_006515b0[];
extern char DAT_006515b8[];
extern char DAT_006515ba[];
extern char DAT_006515c8[];
extern char DAT_006515cc[];
extern char DAT_006515d0[];
extern int FUN_004a76f0();

int FUN_004a7600(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = 0;
  _f.local_4 = 0;
  for (; _f.local_8 < 4; _f.local_8++) {
    _f.local_4 += *(short *)((int)((unsigned int)(int)DAT_006515b0 + ((_f.local_8 + 0) * 2)) + param_1 * 0x62) * *(int *)(DAT_006515c8 + param_1 * 0x62);
  }
  _f.local_4 += *(short *)(DAT_006515b8 + param_1 * 0x62) * *(int *)(DAT_006515cc + param_1 * 0x62);
  _f.local_4 += *(short *)(DAT_006515ba + param_1 * 0x62) * *(int *)(DAT_006515d0 + param_1 * 0x62);
  _f.local_4 += FUN_004a76f0(param_1);
  return _f.local_4;
}
