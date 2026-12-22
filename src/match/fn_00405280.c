// MATCH: exact
// Oracle function at virtual address 0x00405280.

extern unsigned int framebuffer;
extern unsigned char glyph_index;

void draw_vertical_line(int x_2, int y_2, int length)
{
    struct {
        char *position;
        int x;
        int y;
    } f;

    f.position = (char *)framebuffer;
    f.x = x_2;
    f.y = y_2;
    f.position = f.position + (f.y * 0x280 + f.x);
    do {
        *f.position = glyph_index;
        f.position = f.position + 0x280;
        --length;
    } while (0 < length);
}
