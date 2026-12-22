// MATCH: exact
// Oracle function at virtual address 0x00449e00.

extern char DAT_0069c8c4;
extern char DAT_0069c8cc;
int FUN_0040fba0();
int save_screen();
int FUN_00449e50();
int show_area();

void FUN_00449e00()
{
    FUN_0040fba0(0xa);
    save_screen();
    show_area(0, 0, 0x280, 0x1cc);
    DAT_0069c8c4 = 0;
    DAT_0069c8cc = 0;
    FUN_00449e50();
}
