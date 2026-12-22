// MATCH: exact
// Oracle function at virtual address 0x0047f2a0. Written by tools/match_decomp.py from the oracle's instructions.

extern int DAT_0069c994;
extern char DAT_0069ec30[];

int FUN_0047f2a0(int param_1)
{
#pragma pack(push, 1)
  struct {
    int local_c;
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_c = 0;
  _f.local_4 = DAT_0069c994;
  _f.local_8 = 0x64;
  for (; _f.local_c < 0x1a; _f.local_c++) {
    _f.local_8 -= *(unsigned char *)((int)((unsigned int)(int)DAT_0069ec30 + ((param_1 + 0) * 0xe78)) + _f.local_c * 6);
  }
  return _f.local_8;
}
