// MATCH: exact
// Oracle function at virtual address 0x0044b3c0. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_006973dc;
extern char DAT_0069c8d0[];
extern char DAT_0069c9b0[];
extern int DAT_006f734c;
extern int FUN_00406630();
extern int malloc();
extern int strcpy();
struct block_16 { char bytes[16]; };

int __stdcall FUN_0044b3c0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
  struct {
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_c = param_5;
  if (DAT_006973dc >= 0xa) {
    return 0;
  }
  _f.local_4 = (unsigned int)(DAT_006f734c - 0xe0) >> 1;
  _f.local_8 = malloc(0x10);
  *(struct block_16 *)(_f.local_8) = *(struct block_16 *)(param_1);
  *(int *)(DAT_0069c8d0 + DAT_006973dc * 4) = _f.local_8;
  strcpy((int)(DAT_0069c9b0 + DAT_006973dc * 0x32), param_2);
  FUN_00406630(0, _f.local_4, DAT_006973dc * 0x1e + 0x20, 0xe0, 0x20);
  DAT_006973dc++;
  return 1;
}
