// MATCH: exact
// Oracle function at virtual address 0x0049d290. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_0069def2[];
extern char DAT_0069eb35[];
extern char DAT_006b4780[];

int FUN_0049d290(int param_1, int param_2)
{
#pragma pack(push, 1)
  struct {
    int local_8;
    int local_4;
  } _f;
#pragma pack(pop)

  _f.local_8 = (int)(DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90);
  _f.local_4 = 0;
  _f.local_4 += *(unsigned char *)(_f.local_8 + 1) * 0xe;
  _f.local_4 += *(unsigned char *)(_f.local_8 + 0x11) * 0xa;
  _f.local_4 += *(unsigned char *)(_f.local_8 + 0xc) * 0x19;
  _f.local_4 += *(unsigned char *)(_f.local_8 + 0xb) * 0x12;
  if (*(short *)(DAT_0069def2 + (*(unsigned char *)(DAT_0069eb35 + param_1 * 0xe78) << 5)) - 0x258 > _f.local_4) {
    return 0;
  }
  else {
    return 1;
  }
}
