// MATCH: exact
// Oracle function at virtual address 0x00489a20. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_00638ba8;
extern char DAT_006b478a[];
extern char DAT_00718770[];
extern int FUN_004568d0();

int FUN_00489a20(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_4 = FUN_004568d0(*(unsigned char *)(DAT_00718770 + *(unsigned char *)(DAT_006b478a + *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0)));
  return _f.local_4;
}
