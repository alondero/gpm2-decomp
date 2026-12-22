// MATCH: exact
// Oracle function at virtual address 0x004ee590.

extern unsigned int DAT_005b03d8;

void FUN_004ee590(int x, int y, unsigned char *pixels, unsigned short count)
{
    unsigned char *local;

    local = (unsigned char *)DAT_005b03d8;
    local = local + y * 0x140;
    local = local + x;
    while (count--) {
        *local = *pixels;
        pixels = pixels + 1;
        local = local + 1;
    }
}
