// MATCH: exact
// Oracle function at virtual address 0x0043fe60. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_0069c9a0;
extern int DAT_006be744;
extern char DAT_006dd4f8;
extern int DAT_006e8eec;
extern int DAT_006f7344;
extern char DAT_0071e800[];
extern int FUN_00403d00();
extern int FUN_00407de0();
extern int FUN_004091c0();
extern int FUN_00409ad0();
extern int FUN_0044d6a0();

void FUN_0043fe60(int param_1, int param_2)
{
#pragma pack(push, 1)
  struct {
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_4 = param_1 % 4 * 0x66 + 0xf;
  _f.local_8 = param_1 / 4 * 0x39 + 0x23;
  _f.local_4 += DAT_006e8eec;
  _f.local_8 += DAT_006be744;
  if (param_2 != 0) {
    FUN_00409ad0(_f.local_4 - 3, _f.local_8 - 3, 0x46, 0x34, 0x400);
  }
  FUN_004091c0(param_1, _f.local_4, _f.local_8, 0x40, 0x20, DAT_006f7344);
  if ((DAT_0069c9a0 + 0) == param_1) {
    DAT_006dd4f8 = 0xdc;
    FUN_00407de0(_f.local_4 - 1, _f.local_8 - 1, _f.local_4 + 0x40, _f.local_8 + 0x20, 0xb, 0xb, 0);
    FUN_00407de0(_f.local_4 - 2, _f.local_8 - 2, _f.local_4 + 0x41, _f.local_8 + 0x21, 0xb, 0xb, 0);
  }
  else {
    DAT_006dd4f8 = 0xb;
  }
  FUN_00403d00(*(int *)(DAT_0071e800 + param_1 * 4), _f.local_4 + 0x20, _f.local_8 + 0x23, 0);
  if (param_2 != 0) {
    FUN_0044d6a0(_f.local_4 - 3, _f.local_8 - 3, 0x46, 0x34);
  }
}
