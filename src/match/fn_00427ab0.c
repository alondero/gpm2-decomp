// MATCH: exact
// Oracle function at virtual address 0x00427ab0. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_006adb21[];
extern int FUN_0042af30();

int FUN_00427ab0(void)
{
#pragma pack(push, 1)
  struct {
    int local_4;
  } _f;
#pragma pack(pop)

  for (_f.local_4 = 0; _f.local_4 < 0x4e; _f.local_4++) {
    if (*(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae) == 0xe && FUN_0042af30(_f.local_4) == 0) {
      return _f.local_4;
    }
  }
  for (_f.local_4 = 0; _f.local_4 < 0x4e; _f.local_4++) {
    if (*(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae) == 0xe) {
      return _f.local_4;
    }
  }
}
