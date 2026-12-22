// MATCH: exact
// Oracle function at virtual address 0x0051e690.

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned char *DAT_00638ba8;
extern short focus_car;
extern int panel_y;
extern int app_instance;
int draw_panel_text();
void draw_text();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void draw_driver_orders_panel(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    LoadStringA(app_instance, 0x2343, (char *)text_buffer, 0xff);
    jj = (int)text_buffer;
    mm = draw_panel_text(jj, 0x14, 0x1e, 0, 0xb);
    text_colour = 0xdc;
    pp = DAT_00638ba8[focus_car * 0x606 + 0x16];
    if (pp < 0 || pp > 8) {
        pp = 0;
        DAT_00638ba8[focus_car * 0x606 + 0x16] = pp;
    }
    LoadStringA(app_instance, pp + 0x2134, (char *)text_buffer, 0xff);
    gg = (int)text_buffer;
    draw_text(gg, mm, panel_y + 0x1e, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2341, (char *)text_buffer, 0xff);
    ww = (int)text_buffer;
    draw_text(ww, 0x154, 0x12a, 0);
}
