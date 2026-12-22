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
__declspec(dllimport) int __stdcall LoadStringA(int instance, int string_id, char *text, int size);

void draw_driver_orders_panel(void)
{
    int pp;
    int x_2;
    int this_text;
    int the_text;
    int text;

    LoadStringA(app_instance, 0x2343, (char *)text_buffer, 0xff);
    this_text = (int)text_buffer;
    x_2 = draw_panel_text(this_text, 0x14, 0x1e, 0, 0xb);
    text_colour = 0xdc;
    pp = DAT_00638ba8[focus_car * 0x606 + 0x16];
    if (pp < 0 || pp > 8) {
        pp = 0;
        DAT_00638ba8[focus_car * 0x606 + 0x16] = pp;
    }
    LoadStringA(app_instance, pp + 0x2134, (char *)text_buffer, 0xff);
    text = (int)text_buffer;
    draw_text(text, x_2, panel_y + 0x1e, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2341, (char *)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0x154, 0x12a, 0);
}
