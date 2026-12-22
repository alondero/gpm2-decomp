// MATCH: exact
// Oracle function at virtual address 0x00408990.

extern char DAT_006bd6e0[];
extern int load_file();

void FUN_00408990(void)
{
    load_file("map0.dat", (int)DAT_006bd6e0, 0x100);
    load_file("map1.dat", (int)(DAT_006bd6e0 + 0x100), 0x100);
    load_file("map2.dat", (int)(DAT_006bd6e0 + 0x400), 0x100);
    load_file("map3.dat", (int)(DAT_006bd6e0 + 0x500), 0x100);
    load_file("map4.dat", (int)(DAT_006bd6e0 + 0x600), 0x100);
    load_file("map5.dat", (int)(DAT_006bd6e0 + 0x700), 0x100);
    load_file("map6.dat", (int)(DAT_006bd6e0 + 0x800), 0x100);
    load_file("map7.dat", (int)(DAT_006bd6e0 + 0x900), 0x100);
    load_file("map8.dat", (int)(DAT_006bd6e0 + 0xc00), 0x100);
    load_file("map9.dat", (int)(DAT_006bd6e0 + 0xd00), 0x100);
    load_file("map10.dat", (int)(DAT_006bd6e0 + 0xe00), 0x100);
    load_file("map11.dat", (int)(DAT_006bd6e0 + 0xf00), 0x100);
}
