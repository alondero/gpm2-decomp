// MATCH: exact
// Oracle function at virtual address 0x004d6460.

extern unsigned char DAT_005c94a0;
extern unsigned char DAT_005c94a4;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void FUN_004d6460(int param_1, int redraw)
{
    restore_area(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
        *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    if (redraw != 0) {
        show_area(*(unsigned int *)(&DAT_005c94a0 + param_1 * 0xc),
            *(unsigned int *)(&DAT_005c94a4 + param_1 * 0xc), 0x10, 0x10);
    }
}
