// MATCH: exact
// Oracle function at virtual address 0x00518e90.

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int app_instance;
extern int DAT_006f7390;
void draw_page_background();
void draw_text();
void draw_picture();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void FUN_00518e90(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    mm = 0;
    pp = 0x32;
    draw_page_background(0x31);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1d92, (char *)text_buffer, 0xff);
    jj = (int)text_buffer;
    draw_text(jj, pp, 0x5a, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2321, (char *)text_buffer, 0xff);
    gg = (int)text_buffer;
    draw_text(gg, pp, 0x41, 0);
    text_colour = 0xb;
    for (; mm < 6; mm++) {
        draw_picture(0, 0xc8, mm * 25 + 0x96, 0x14, 0x14, (int)&DAT_006f7390);
        LoadStringA(app_instance, mm + 0x1d93, (char *)text_buffer, 0xff);
        ww = (int)text_buffer;
        draw_text(ww, pp, mm * 25 + 0x96, 0);
    }
}
