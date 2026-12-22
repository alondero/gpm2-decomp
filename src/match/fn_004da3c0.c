// MATCH: exact
// Oracle function at virtual address 0x004da3c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "mail.h"
#include "team.h"

extern int page_choice_3;
extern unsigned char DAT_0069ec14;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char *manager_names;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
unsigned char * money_text(unsigned int amount);
int sprintf();

void draw_mannings_mail(int team)
{
    char *slot23_2;
    char *slot22_2;
    char *slot21_2;
    char *slot20_2;
    char *this_slot19;
    char *slot18_2;
    char *slot17_2;
    char *slot16_2;
    char *slot15_2;
    char *slot14_2;
    char *slot13_2;
    char *slot12_2;
    char *slot11_2;
    char *slot10_2;
    char *slot9_2;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int row_l;
    unsigned char short_name_2[32];
    int line_2;
    unsigned int i;
    char the_text[252];
    int the_base;

    i = 0x78;
    line_2 = 0x7c;
    LoadStringA(app_instance, 0xc09, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    sprintf(the_text, slot0_2);
    draw_text(the_text, 0x78, 0x57, 0);
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    sprintf(the_text, slot1_2, trim_name((&manager_names)[teams[team].manager],
        short_name_2));
    draw_text(the_text, 0x78, line_2, 0);
    line_2 = line_2 + 0x10;
    if (mail[team][page_choice_3].values[1] == 0) {
        LoadStringA(app_instance, 0xc08, &text_buffer, 0xff);
        slot2_2 = &text_buffer;
        draw_text(slot2_2, 0x78, 100, 0);
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc0a, &text_buffer, 0xff);
        slot3_2 = &text_buffer;
        draw_text(slot3_2, 0x78, line_2, 0);
        LoadStringA(app_instance, 0xc0b, &text_buffer, 0xff);
        slot4_2 = &text_buffer;
        sprintf(the_text, slot4_2, driver_name(mail[team][page_choice_3].values[0]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc0d, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        draw_text(slot5_2, 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc0e, &text_buffer, 0xff);
        slot6_2 = &text_buffer;
        draw_text(slot6_2, 0x78, line_2, 0);
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        slot7_2 = &text_buffer;
        draw_text(slot7_2, 0x78, line_2, 0);
    }
    else if (mail[team][page_choice_3].values[0] == 0x14) {
        LoadStringA(app_instance, 0x2292, &text_buffer, 0xff);
        this_slot8 = &text_buffer;
        draw_text(this_slot8, 0x78, 100, 0);
        line_2 = line_2 + 0xf;
        LoadStringA(app_instance, 0x2293, &text_buffer, 0xff);
        slot9_2 = &text_buffer;
        draw_text(slot9_2, 0x78, line_2, 0);
        line_2 = line_2 + 0xf;
        LoadStringA(app_instance, 0x2294, &text_buffer, 0xff);
        slot10_2 = &text_buffer;
        draw_text(slot10_2, 0x78, line_2, 0);
        line_2 = line_2 + 0x19;
        LoadStringA(app_instance, 0x6b, &text_buffer, 0xff);
        slot11_2 = &text_buffer;
        draw_text(slot11_2, 0x78, line_2, 0);
        the_base = line_2;
        line_2 = line_2 + 0xf;
        LoadStringA(app_instance, 0x6c, &text_buffer, 0xff);
        slot12_2 = &text_buffer;
        draw_text(slot12_2, 0x78, line_2, 0);
        line_2 = line_2 + 0xf;
        LoadStringA(app_instance, 0x133, &text_buffer, 0xff);
        slot13_2 = &text_buffer;
        draw_text(slot13_2, 0x78, line_2, 0);
        for (row_l = 3; row_l < 6; row_l = row_l + 1) {
            LoadStringA(app_instance, 0x2237, &text_buffer, 0xff);
            slot14_2 = &text_buffer;
            draw_text(slot14_2, 0xdc, (row_l - 3) * 15 + the_base, 0);
            if (((&DAT_0069ec14)[player_team * 0xe78 + row_l * 4] & 2) == 2) {
                LoadStringA(app_instance, 0x2238, &text_buffer, 0xff);
                slot15_2 = &text_buffer;
                draw_text(slot15_2, 300, (row_l - 3) * 15 + the_base, 0);
            }
            if (((&DAT_0069ec14)[player_team * 0xe78 + row_l * 4] & 4) == 4) {
                LoadStringA(app_instance, 0x2239, &text_buffer, 0xff);
                slot16_2 = &text_buffer;
                draw_text(slot16_2, 0x15e, (row_l - 3) * 15 + the_base, 0);
            }
        }
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        slot17_2 = &text_buffer;
        draw_text(slot17_2, 0x78, line_2, 0);
    }
    else {
        LoadStringA(app_instance, 0xc08, &text_buffer, 0xff);
        slot18_2 = &text_buffer;
        draw_text(slot18_2, 0x78, 100, 0);
        LoadStringA(app_instance, 0xc11, &text_buffer, 0xff);
        this_slot19 = &text_buffer;
        sprintf(the_text, this_slot19, money_text(mail[team][page_choice_3].values[1]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, i, line_2, 0);
        LoadStringA(app_instance, 0xc12, &text_buffer, 0xff);
        slot20_2 = &text_buffer;
        sprintf(the_text, slot20_2, driver_name(mail[team][page_choice_3].values[0]));
        line_2 = line_2 + 0x10;
        draw_text(the_text, i, line_2, 0);
        line_2 = line_2 + 0x10;
        LoadStringA(app_instance, 0xc14, &text_buffer, 0xff);
        slot21_2 = &text_buffer;
        draw_text(slot21_2, 0x78, line_2, 0);
    }
    line_2 = line_2 - 0x10;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    slot22_2 = &text_buffer;
    draw_coloured_panel_text(slot22_2, 0x122, line_2 + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xa18, &text_buffer, 0xff);
    slot23_2 = &text_buffer;
    draw_text(slot23_2, 0x122, line_2 + 0x32, 0);
}
