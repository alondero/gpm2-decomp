// MATCH: exact
// Oracle function at virtual address 0x0040f750. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_006f7390[];
extern unsigned char DAT_0071540c;
extern int FUN_004091c0();
extern int FUN_0044d6a0();
extern int FUN_0049d850();

void FUN_0040f750(void)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  return;
  _f.local_4 = 0x1e;
  FUN_0049d850(_f.local_4, 0x172, 0x14, 0x14);
  FUN_004091c0(DAT_0071540c == 0 ? 0 : 1, _f.local_4, 0x172, 0x14, 0x14, (int)DAT_006f7390);
  FUN_0044d6a0(_f.local_4, 0x172, 0x14, 0x14);
}
