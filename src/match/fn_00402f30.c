// MATCH: exact
// Oracle function at virtual address 0x00402f30.


extern int unused_0;
extern int unused_1;

void fill_bitmap_row(int *bitmap, int screen, int row, int colour)
{
    int colour_k;
    int rows;
    int b;
    int visible_width;
    int stride;

    stride = 0x280;
    visible_width = 0x27e;
    rows = bitmap[2];
    if (rows > 0) {
        colour_k = (rows - 1 - row) * stride + screen;
    } else {
        colour_k = row * stride + screen;
    }
    for (b = 0; visible_width > b; b++) {
        *(char *)colour_k = (char)colour;
        colour_k++;
    }
}
