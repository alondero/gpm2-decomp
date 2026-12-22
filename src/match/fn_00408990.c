// MATCH: exact
// Oracle function at virtual address 0x00408990. Written by tools/match_decomp.py from the oracle's instructions.

extern char DAT_006bd6e0[];
extern int FUN_00403340();

void FUN_00408990(void)
{

  FUN_00403340("map0.dat", (int)DAT_006bd6e0, 0x100);
  FUN_00403340("map1.dat", (int)(DAT_006bd6e0 + 0x100), 0x100);
  FUN_00403340("map2.dat", (int)(DAT_006bd6e0 + 0x400), 0x100);
  FUN_00403340("map3.dat", (int)(DAT_006bd6e0 + 0x500), 0x100);
  FUN_00403340("map4.dat", (int)(DAT_006bd6e0 + 0x600), 0x100);
  FUN_00403340("map5.dat", (int)(DAT_006bd6e0 + 0x700), 0x100);
  FUN_00403340("map6.dat", (int)(DAT_006bd6e0 + 0x800), 0x100);
  FUN_00403340("map7.dat", (int)(DAT_006bd6e0 + 0x900), 0x100);
  FUN_00403340("map8.dat", (int)(DAT_006bd6e0 + 0xc00), 0x100);
  FUN_00403340("map9.dat", (int)(DAT_006bd6e0 + 0xd00), 0x100);
  FUN_00403340("map10.dat", (int)(DAT_006bd6e0 + 0xe00), 0x100);
  FUN_00403340("map11.dat", (int)(DAT_006bd6e0 + 0xf00), 0x100);
}
