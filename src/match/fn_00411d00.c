// MATCH: exact
// Oracle function at virtual address 0x00411d00.

extern unsigned int DAT_0058aa10;
extern unsigned char DAT_006b7610;
unsigned int unpack_pcx(unsigned char *screen, unsigned char *data, int screen_width, int width, int height, unsigned int flags);

void draw_menu_strip(void)
{
    unpack_pcx(DAT_0058aa10, &(&DAT_006b7610)[0x80], 0, 0x280, 0x15, 0);
}
