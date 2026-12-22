// MATCH: exact
// Oracle function at virtual address 0x0040bc70. Written by tools/match_decomp.py from the oracle's instructions.

extern unsigned char DAT_006ba6e3;
extern int DAT_00715078;
extern char DAT_00715434[];
struct block_10 { char bytes[10]; };
extern int FUN_0040bd00();
extern int FUN_0040fc10();
extern int tolower();

void FUN_0040bc70(void)
{
#pragma pack(push, 1)
  struct {
    char local_c[12];
  } _f;
#pragma pack(pop)

  *(struct block_10 *)_f.local_c = *(struct block_10 *)DAT_00715434;
  if (*(char *)(_f.local_c + DAT_006ba6e3) == tolower(DAT_00715078)) {
    DAT_006ba6e3++;
    if (*(char *)(_f.local_c + DAT_006ba6e3) == 0) {
      DAT_006ba6e3 = 0;
      FUN_0040fc10();
    }
  }
  else {
    DAT_006ba6e3 = 0;
  }
  FUN_0040bd00();
}
