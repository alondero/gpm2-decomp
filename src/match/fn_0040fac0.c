// MATCH: exact
// Oracle function at virtual address 0x0040fac0.

int recolour_screen();

void grey_out_screen(int redraw)
{
    recolour_screen("mapgf.dat", redraw);
}
