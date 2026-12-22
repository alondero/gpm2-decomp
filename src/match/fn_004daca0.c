// MATCH: exact
// Oracle function at virtual address 0x004daca0.

#include "mail.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int page_choice_3;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_doctor_mail(int team)
{
    int text_3;
    int text_2;
    int the_text;
    int text;
    int format_9;
    int this_format;
    int format_8;
    int format_7;
    int format_f;
    int format_6;
    int format;
    int text_l;
    int this_text;
    int format_5;
    int text_k;
    int the_format;
    int format_10;
    int text_j;
    int format_4;
    int a;
    int p;
    int absence_races_k;
    char text_9[200];

    a = 0x68;
    LoadStringA(app_instance, 0xfaa, (int)text_buffer, 0xff);
    format_4 = (int)text_buffer;
    sprintf((int)text_9, format_4);
    draw_text((int)text_9, 0x78, 0x57, 0);
    a += 0x10;
    LoadStringA(app_instance, 0xfab, (int)text_buffer, 0xff);
    text_j = (int)text_buffer;
    p = draw_text(text_j, 0x78, a, 0);
    a += 0x10;
    switch (mail[team][page_choice_3].values[1]) {
    case 0:
        LoadStringA(app_instance, 0xfc1, (int)text_buffer, 0xff);
        format_10 = (int)text_buffer;
        sprintf((int)text_9, format_10, driver_name(mail[team][page_choice_3].values[0]));
        a += 0x10;
        p = draw_text((int)text_9, 0x78, a, 0);
        absence_races_k = (char)drivers[mail[team][page_choice_3].values[0]].absence_races;
        LoadStringA(app_instance, 0xfc2, (int)text_buffer, 0xff);
        the_format = (int)text_buffer;
        sprintf((int)text_9, the_format, absence_races_k);
        a += 0x10;
        p = draw_text((int)text_9, 0x78, a, 0);
        break;
    default:
        if ((unsigned int)mail[team][page_choice_3].values[1] >= 0x64) {
            a += 0x10;
            LoadStringA(app_instance, 0xc80, (int)text_buffer, 0xff);
            text_k = (int)text_buffer;
            p = draw_text(text_k, 0x78, a, 0);
            LoadStringA(app_instance, 0xc81, (int)text_buffer, 0xff);
            format_5 = (int)text_buffer;
            sprintf((int)text_9, format_5, driver_name(mail[team][page_choice_3].values[0]));
            a += 0x10;
            p = draw_text((int)text_9, 0x78, a, 0);
            a += 0x10;
            LoadStringA(app_instance, 0xc82, (int)text_buffer, 0xff);
            this_text = (int)text_buffer;
            p = draw_text(this_text, 0x78, a, 0);
        }
        else {
            a += 0x10;
            LoadStringA(app_instance, 0xfac, (int)text_buffer, 0xff);
            text_l = (int)text_buffer;
            p = draw_text(text_l, 0x78, a, 0);
            LoadStringA(app_instance, 0xfad, (int)text_buffer, 0xff);
            format = (int)text_buffer;
            sprintf((int)text_9, format, driver_name(mail[team][page_choice_3].values[0]));
            a += 0x10;
            p = draw_text((int)text_9, 0x78, a, 0);
            switch (mail[team][page_choice_3].values[1]) {
            case 1:
                LoadStringA(app_instance, 0xfae, (int)text_buffer, 0xff);
                format_6 = (int)text_buffer;
                sprintf((int)text_9, format_6);
                break;
            case 2:
                LoadStringA(app_instance, 0xfaf, (int)text_buffer, 0xff);
                format_f = (int)text_buffer;
                sprintf((int)text_9, format_f);
                break;
            case 3:
                LoadStringA(app_instance, 0xfb0, (int)text_buffer, 0xff);
                format_7 = (int)text_buffer;
                sprintf((int)text_9, format_7);
                break;
            case 4:
                LoadStringA(app_instance, 0xfb1, (int)text_buffer, 0xff);
                format_8 = (int)text_buffer;
                sprintf((int)text_9, format_8);
                break;
            case 5:
                LoadStringA(app_instance, 0xfbe, (int)text_buffer, 0xff);
                this_format = (int)text_buffer;
                sprintf((int)text_9, this_format);
                break;
            default:
                LoadStringA(app_instance, 0xfbf, (int)text_buffer, 0xff);
                format_9 = (int)text_buffer;
                sprintf((int)text_9, format_9);
                break;
            }
            p = draw_text((int)text_9, p, a, 0);
        }
        break;
    }
    if (mail[team][page_choice_3].values[1] == 0x64) {
        LoadStringA(app_instance, 0xc83, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        strcpy((int)text_9, text);
    }
    else {
        LoadStringA(app_instance, 0xfc0, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcpy((int)text_9, the_text);
    }
    a += 0x20;
    p = draw_text((int)text_9, 0x78, a, 0);
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_coloured_panel_text(text_2, 0x122, a + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfca, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x122, a + 0x32, 0);
}
