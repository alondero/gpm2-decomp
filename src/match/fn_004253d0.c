// MATCH: exact
// Oracle function at virtual address 0x004253d0.

extern int sponsor_order;
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void draw_offer_bar(int x, int y, int width, int height, int value, int term,
    int drawn)
{
    int local_1;
    int iVar2;
    int local_c;

    local_1 = width + x - 2;
    iVar2 = width - 5;
    if ((&sponsor_order)[term + 2] != 0) {
        local_c = ((value - (&sponsor_order)[term]) * iVar2) / (&sponsor_order)[term + 2]
            ;
        local_c = (local_c < iVar2 ? local_c : iVar2) > 0 ? (local_c < iVar2 ? local_c : iVar2) : 0;
    }
    else {
        if (value >= (int)(&sponsor_order + 1)[term]) {
            local_c = iVar2;
        }
        else {
            local_c = 0;
        }
    }
    restore_area(x, y, width, height);
    if (drawn != 0) {
        fill_rectangle(local_1 - local_c, y + 2, local_1 + 1, height + y - 2, 0xe0);
        draw_bevel(local_1 - local_c, y + 1, local_1 + 1, height + y - 1, 10, 10, 0);
    }
}
