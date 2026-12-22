// MATCH: exact
// Oracle function at virtual address 0x0040fa50.

extern int memory_dc;
extern int window_dc;
void recolour_screen();
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void restore_colours_after_report(int param_1)
{
    recolour_screen("remapfli.dat", 0);
    if (param_1 != 0) {
        WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, memory_dc, 0, 0);
    }
}
