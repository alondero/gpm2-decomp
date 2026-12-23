// MATCH: exact
// Oracle function at virtual address 0x004428f0.

extern unsigned char chosen_circuit;
extern int framebuffer;
extern int draw_outline();
extern int show_area();

void draw_chosen_circuit(int redraw)
{
    int chosen_circuit_j;
    int n;
    int local_3;
    int x_9;
    int the_screen;
    int unread;
    int local_12;
    int i;
    int y_j;

    chosen_circuit_j = chosen_circuit;
    x_9 = chosen_circuit_j % 5 * 0x51 + 0x21;
    y_j = (chosen_circuit_j / 5 & 3) * 0x64 + 0x32;
    unread = 0;
    the_screen = framebuffer;
    local_3 = y_j * 0x280 + x_9;
    draw_outline(x_9 - 4, y_j - 4, 0x48, 0x48, 0xb);
    draw_outline(x_9 - 2, y_j - 2, 0x44, 0x44, 0xb);
    draw_outline(x_9 - 1, y_j - 1, 0x42, 0x42, 0xa);
    draw_outline(x_9 - 3, y_j - 3, 0x46, 0x46, 0xa);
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
        show_area(x_9 - 4, y_j - 4, 0x48, 0x48);
    }
}
