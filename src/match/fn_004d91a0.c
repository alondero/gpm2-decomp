// MATCH: exact
// Oracle function at virtual address 0x004d91a0.

#include "team.h"

extern char DAT_005beb92[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beba2[];
extern char DAT_005beba6[];
extern char DAT_005bebaa[];
extern char DAT_005bebae[];
extern int page_choice_3;
extern char engineer_names[];
extern char designer_names[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern char component_names[];
extern char research_line_names[];
extern int draw_text();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_designer_mail(int team)
{
    int format_b;
    int text_h;
    int format_2;
    int text_8;
    int text_g;
    int format_a;
    int text_7;
    int text_f;
    int text_6;
    int text_5;
    int text_4;
    int text_c;
    int text_3;
    int text_2;
    int the_text;
    int format_j;
    int format_i;
    int format_9;
    int text_o;
    int text;
    int this_format;
    int text_15;
    int format_8;
    int format_h;
    int the_title;
    int format_7;
    int title_2;
    int format;
    int text_l;
    int this_text;
    char text_k[252];
    int text_j;
    int a;
    int string_id_l;
    int p;
    char text_9[252];
    int local_8;

    a = 0x8c;
    if (*(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a) == 5) {
        LoadStringA(app_instance, 0x3b7f, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        draw_text(this_text, 0x78, 0x64, 0);
    }
    else {
        LoadStringA(app_instance, 0xbb8, (int)text_buffer, 0xff);
        text_l = (int)text_buffer;
        draw_text(text_l, 0x78, 0x64, 0);
    }
    text_j = (int)(designer_names + find_designer(team) * 0x14);
    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
    format = (int)text_buffer;
    sprintf((int)text_k, format, text_j);
    switch (*(int *)(DAT_005beb92 + team * 0xb7c + page_choice_3 * 0x2a)) {
    case 5:
        string_id_l = *(int *)(DAT_005beb9a + team * 0xb7c + page_choice_3 * 0x2a);
        if (string_id_l != 0) {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x3b80, (int)text_buffer, 0xff);
            format_7 = (int)text_buffer;
            sprintf((int)text_9, format_7, title_2, string_id_l);
        }
        else {
            LoadStringA(app_instance, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) + 0x1cca, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            LoadStringA(app_instance, 0x3b7e, (int)text_buffer, 0xff);
            format_h = (int)text_buffer;
            sprintf((int)text_9, format_h, the_title);
        }
        draw_text((int)text_9, 0x78, a, 0);
        break;
    case 0:
        LoadStringA(app_instance, 0xbb9, (int)text_buffer, 0xff);
        format_8 = (int)text_buffer;
        sprintf((int)text_9, format_8, *(int *)(research_line_names + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)text_9, 0x78, a, 0);
        a += 0x10;
        string_id_l = *(int *)(DAT_005beb9a + team * 0xb7c + page_choice_3 * 0x2a);
        if ((string_id_l & 0x20) != 0) {
            LoadStringA(app_instance, 0xbbc, (int)text_buffer, 0xff);
            text_15 = (int)text_buffer;
            draw_text(text_15, 0x78, a, 0);
            a += 0x14;
        }
        else {
            local_8 = (unsigned int)(*(int *)(DAT_005beba2 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
            if ((unsigned int)local_8 >= 0x64) {
                local_8 = 0x63;
            }
            if ((string_id_l & 2) != 0) {
                LoadStringA(app_instance, 0xbbd, (int)text_buffer, 0xff);
                this_format = (int)text_buffer;
                sprintf((int)text_9, this_format, local_8);
                a += 0x10;
                draw_text((int)text_9, 0x78, a, 0);
            }
            else {
                a += 0x10;
                LoadStringA(app_instance, 0xbbe, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                draw_text(text, 0x78, a, 0);
            }
            if ((unsigned int)local_8 > 0x32) {
                local_8 = (unsigned int)(*(int *)(DAT_005beba6 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                if ((unsigned int)local_8 >= 0x64) {
                    local_8 = 0x63;
                }
                if ((string_id_l & 4) != 0) {
                    a += 0x10;
                    LoadStringA(app_instance, 0xbbf, (int)text_buffer, 0xff);
                    text_o = (int)text_buffer;
                    draw_text(text_o, 0x78, a, 0);
                }
                else {
                    if ((string_id_l & 8) != 0) {
                        LoadStringA(app_instance, 0xbc0, (int)text_buffer, 0xff);
                        format_9 = (int)text_buffer;
                        sprintf((int)text_9, format_9, local_8);
                        a += 0x10;
                        draw_text((int)text_9, 0x78, a, 0);
                    }
                }
                local_8 = (unsigned int)(*(int *)(DAT_005beba6 + team * 0xb7c + page_choice_3 * 0x2a) * 0x64) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                if ((string_id_l & 0x10) == 0 && (string_id_l & 0x40) != 0 && (unsigned int)local_8 > 0x32) {
                    local_8 = (unsigned int)(*(int *)(DAT_005bebaa + team * 0xb7c + page_choice_3 * 0x2a) * 0x190) / *(int *)(DAT_005bebae + team * 0xb7c + page_choice_3 * 0x2a);
                    if ((unsigned int)local_8 >= 0x64) {
                        local_8 = 0x63;
                    }
                    LoadStringA(app_instance, 0xbc2, (int)text_buffer, 0xff);
                    format_i = (int)text_buffer;
                    sprintf((int)text_9, format_i, local_8);
                    a += 0x10;
                    draw_text((int)text_9, 0x78, a, 0);
                    text_j = (int)(engineer_names + find_engineer(team) * 0x14);
                    LoadStringA(app_instance, 0xbdc, (int)text_buffer, 0xff);
                    format_j = (int)text_buffer;
                    sprintf((int)text_k, format_j, text_j);
                }
            }
        }
        a += 0x10;
        if ((string_id_l & 0x380) != 0) {
            LoadStringA(app_instance, 0xbc3, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            draw_text(the_text, 0x78, a, 0);
            p = 0x78;
            a += 0x10;
            switch ((unsigned int)(string_id_l & 0x380) >> 7) {
            case 1:
                LoadStringA(app_instance, 0xbc4, (int)text_buffer, 0xff);
                text_2 = (int)text_buffer;
                p = draw_text(text_2, p, a, 0);
                break;
            case 2:
                LoadStringA(app_instance, 0xbc5, (int)text_buffer, 0xff);
                text_3 = (int)text_buffer;
                p = draw_text(text_3, p, a, 0);
                break;
            case 3:
                LoadStringA(app_instance, 0xbc6, (int)text_buffer, 0xff);
                text_c = (int)text_buffer;
                p = draw_text(text_c, p, a, 0);
                break;
            case 4:
                LoadStringA(app_instance, 0xbc7, (int)text_buffer, 0xff);
                text_4 = (int)text_buffer;
                p = draw_text(text_4, p, a, 0);
                break;
            case 5:
                LoadStringA(app_instance, 0xbc8, (int)text_buffer, 0xff);
                text_5 = (int)text_buffer;
                p = draw_text(text_5, p, a, 0);
                break;
            case 6:
                LoadStringA(app_instance, 0xbc9, (int)text_buffer, 0xff);
                text_6 = (int)text_buffer;
                p = draw_text(text_6, p, a, 0);
                break;
            case 7:
                LoadStringA(app_instance, 0xbca, (int)text_buffer, 0xff);
                text_f = (int)text_buffer;
                p = draw_text(text_f, p, a, 0);
                break;
            }
            LoadStringA(app_instance, 0xbcb, (int)text_buffer, 0xff);
            text_7 = (int)text_buffer;
            draw_text(text_7, p, a, 0);
            a += 0x10;
        }
        if (teams[player_team].line_progress[*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a)] >= 0xa) {
            LoadStringA(app_instance, 0xbdb, (int)text_buffer, 0xff);
            format_a = (int)text_buffer;
            sprintf((int)text_9, format_a, teams[player_team].line_progress[*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a)] / 0xa);
            a += 0x10;
            draw_text((int)text_9, 0x78, a, 0);
        }
        break;
    case 3:
        string_id_l = 0x20d0;
        if (*(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) == 0) {
            string_id_l++;
        }
        LoadStringA(app_instance, string_id_l, (int)text_buffer, 0xff);
        text_g = (int)text_buffer;
        draw_text(text_g, 0x78, a, 0);
        a += 0x10;
        break;
    case 1:
        LoadStringA(app_instance, 0x20d2, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_text(text_8, 0x78, a, 0);
        a += 0x10;
        break;
    case 2:
        LoadStringA(app_instance, 0x20d3, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text_9, format_2, *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a));
        p = draw_text((int)text_9, 0x78, a, 0);
        a += 0x1e;
        LoadStringA(app_instance, 0x20d4, (int)text_buffer, 0xff);
        text_h = (int)text_buffer;
        draw_text(text_h, 0x78, a, 0);
        break;
    case 4:
        LoadStringA(app_instance, 0x2359, (int)text_buffer, 0xff);
        format_b = (int)text_buffer;
        sprintf((int)text_9, format_b, *(int *)(component_names + *(int *)(DAT_005beb96 + team * 0xb7c + page_choice_3 * 0x2a) * 4));
        draw_text((int)text_9, 0x78, a, 0);
        break;
    }
    draw_text((int)text_k, 0x78, 0x57, 0);
    draw_coloured_panel_text(text_j, 0x122, a + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(text_j, 0x122, a + 0x32, 0);
}
