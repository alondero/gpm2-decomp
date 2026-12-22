// MATCH: exact
// Oracle function at virtual address 0x004f3110.

#include "supplier.h"
#include "team.h"

extern int supplier_kind;
extern int page_choice_2;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_panel_text();
extern int draw_box();
extern int draw_approximate_price();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_supplier_offer_panel(void)
{
    int the_text;
    int text_2;
    int text;
    int this_format;
    int format;
    int format_5;
    int the_format;
    int team_2;
    int local_ac;
    int count_8;
    char text_k[152];
    int b;
    int a;
    int count;

    team_2 = 0;
    b = 0x32;
    count = 0;
    a = 0x28;
    draw_box(0xd4, 0xa6, 0x125, 0x59, 3);
    text_colour = 0xdc;
    switch (supplier_kind) {
    case 1:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        the_format = (int)text_buffer;
        sprintf((int)text_k, the_format, (int)(tyre_suppliers[page_choice_2].name));
        local_ac = teams[team_2].tyre_supplier;
        break;
    case 2:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        format_5 = (int)text_buffer;
        sprintf((int)text_k, format_5, (int)(fuel_suppliers[page_choice_2].name));
        local_ac = teams[team_2].fuel_supplier;
        break;
    case 3:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_k, format, (int)(parts_suppliers[page_choice_2].name));
        local_ac = teams[team_2].parts_supplier;
        break;
    case 4:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_k, this_format, (int)(security_firms[page_choice_2].name));
        local_ac = teams[team_2].security_adviser;
        break;
    }
    draw_panel_text((int)text_k, 0xf, 0x1e, 0, 0xdc);
    text_colour = 0xb;
    count_8 = 0;
    for (; team_2 < 0xd; team_2++) {
        if (teams[team_2].control != 2) {
            if (count == 3) {
                count = 0;
                b += 0x14;
            }
            switch (supplier_kind) {
            case 1:
                local_ac = teams[team_2].tyre_supplier;
                break;
            case 2:
                local_ac = teams[team_2].fuel_supplier;
                break;
            case 3:
                local_ac = teams[team_2].parts_supplier;
                break;
            case 4:
                local_ac = teams[team_2].security_adviser;
                break;
            }
            if (local_ac == page_choice_2) {
                draw_panel_text((int)(team_names + teams[team_2].name * 0x14), count * 0x5a + a, b, 0, text_colour);
                count++;
                count_8++;
            }
        }
    }
    if (count_8 == 0) {
        LoadStringA(app_instance, 0x3b7d, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        draw_panel_text(text, a, b, 0, 0xb);
    }
    LoadStringA(app_instance, 0x270e, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_panel_text(text_2, 0x12, 0x78, 0, 0xdc);
    LoadStringA(app_instance, 0x3aa6, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_panel_text(the_text, 0x12, 0x9b, 0, 0xdc);
    draw_approximate_price(0);
}
