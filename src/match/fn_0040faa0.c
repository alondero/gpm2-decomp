// MATCH: exact
// Oracle function at virtual address 0x0040faa0.

int recolour_screen();

void FUN_0040faa0(int redraw)
{
    recolour_screen("remapcol.dat", redraw);
}
