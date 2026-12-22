// MATCH: exact
// Oracle function at virtual address 0x00405280.

extern unsigned int framebuffer;
extern unsigned char glyph_index;

void FUN_00405280(int param_1, int param_2, int param_3)
{
    struct {
        char *position;
        int x;
        int y;
    } f;

    f.position = (char *)framebuffer;
    f.x = param_1;
    f.y = param_2;
    f.position = f.position + (f.y * 0x280 + f.x);
    do {
        *f.position = glyph_index;
        f.position = f.position + 0x280;
        --param_3;
    } while (0 < param_3);
}
