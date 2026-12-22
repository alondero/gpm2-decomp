// MATCH: exact
// Oracle function at virtual address 0x00409ad0.

extern int saved_screen;
extern char DAT_006bd6e0[];
extern int framebuffer;

void shade_area(int x, int y, int width, int height, int shade)
{
#pragma pack(push, 1)
    struct {
        int screen;
        int i;
        int j;
        int local_8;
        int saved;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.saved = saved_screen;
    _f.screen = framebuffer;
    _f.saved += y * 0x280 + x;
    _f.screen += y * 0x280 + x;
    for (_f.i = 0; _f.i < height; _f.i++) {
        for (_f.j = 0; _f.j < width; _f.j++) {
            *(char *)(_f.screen) = *(char *)(DAT_006bd6e0 + *(unsigned char *)(_f.saved) + shade);
            _f.saved++;
            _f.screen++;
        }
        _f.saved += 0x280;
        _f.saved -= width;
        _f.screen += 0x280;
        _f.screen -= width;
    }
}
