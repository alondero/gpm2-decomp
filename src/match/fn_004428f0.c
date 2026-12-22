// MATCH: exact
// Oracle function at virtual address 0x004428f0.

extern int unused_0;
extern int unused_1;
extern unsigned char chosen_circuit;
extern int framebuffer;
extern int draw_outline();
extern int show_area();

void draw_chosen_circuit(int redraw)
{
    int local_8;
    int local_1;
    int the_screen;
    int n;
    int local_3;
    int local_12;
    int local_2;
    int i;
    int local_4;

    local_8 = chosen_circuit;
    local_1 = local_8 % 5 * 0x51 + 0x21;
    local_2 = (local_8 / 5 & 3) * 0x64 + 0x32;
    local_4 = 0;
    the_screen = framebuffer;
    local_3 = local_2 * 0x280 + local_1;
    draw_outline(local_1 - 4, local_2 - 4, 0x48, 0x48, 0xb);
    draw_outline(local_1 - 2, local_2 - 2, 0x44, 0x44, 0xb);
    draw_outline(local_1 - 1, local_2 - 1, 0x42, 0x42, 0xa);
    draw_outline(local_1 - 3, local_2 - 3, 0x46, 0x46, 0xa);
    local_12 = local_3 + the_screen;
    for (n = 0; n < 0x40; n++) {
        for (i = 0; i < 0x40; i++) {
            if (*(unsigned char *)(local_12) == 0x23) {
                *(char *)(local_12) = 0xb;
            }
            local_12++;
        }
        local_12 -= 0x40;
        local_12 += 0x280;
    }
    if (redraw != 0) {
        show_area(local_1 - 4, local_2 - 4, 0x48, 0x48);
    }
}
