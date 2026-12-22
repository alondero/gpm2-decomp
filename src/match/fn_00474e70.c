// MATCH: exact
// Oracle function at virtual address 0x00474e70. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069ec14[];
extern char DAT_0069ec18[];
extern char DAT_0069ec1c[];
extern char DAT_0069ec20[];

int FUN_00474e70(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_4 = (unsigned int)*(int *)(DAT_0069ec14 + param_1 * 0xe78) / *(int *)(DAT_0069ec18 + param_1 * 0xe78);
  _f.local_4 += (unsigned int)*(int *)(DAT_0069ec1c + param_1 * 0xe78) / *(int *)(DAT_0069ec20 + param_1 * 0xe78);
  return _f.local_4;
}
