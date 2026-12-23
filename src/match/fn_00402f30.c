// MATCH: exact
// Oracle function at virtual address 0x00402f30.


extern int unused_0;
extern int unused_1;

void fill_bitmap_row(int *bitmap, int screen, int row, int colour)
{
    int colour_k;
    int mm;
    int b;
    int ww;
    int gg;

    gg = 0x280;
    ww = 0x27e;
    mm = bitmap[2];
    if (mm > 0) {
        colour_k = (mm - 1 - row) * gg + screen;
    } else {
        colour_k = row * gg + screen;
    }
    for (b = 0; ww > b; b++) {
        *(char *)colour_k = (char)colour;
        colour_k++;
    }
}
