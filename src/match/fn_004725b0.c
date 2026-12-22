// MATCH: exact
// Oracle function at virtual address 0x004725b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char currency_glyph;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069ec14;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717d80;
int draw_panel_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int draw_insurance_costs(void);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_insurance_page(void)
{
    char *this_row_format;
    char *row3_7;
    char *this_row2;
    char *this_row1;
    char *the_fallback;
    char *the_label3;
    char *the_label2;
    char *the_label1;
    char *the_heading2;
    char *the_heading1;
    int the_loop;
    int the_position;
    int width_9;
    char text_9[92];

    the_position = 0x172;
    draw_page_background(0x19);
    LoadStringA(app_instance, 0x3afe, &text_buffer, 0xff);
    the_heading1 = &text_buffer;
    width_9 = draw_panel_text(the_heading1, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x17c0, &text_buffer, 0xff);
    the_heading2 = &text_buffer;
    draw_panel_text(the_heading2, width_9, 0x40, 6, 0xb);
    LoadStringA(app_instance, 0x2234, &text_buffer, 0xff);
    the_label1 = &text_buffer;
    draw_panel_text(the_label1, 0x22, 0x68, 0, 100);
    LoadStringA(app_instance, 0x2235, &text_buffer, 0xff);
    the_label2 = &text_buffer;
    draw_panel_text(the_label2, 0x22, 0x9a, 0, 100);
    LoadStringA(app_instance, 0x2236, &text_buffer, 0xff);
    the_label3 = &text_buffer;
    draw_panel_text(the_label3, 0x22, 0xcc, 0, 100);
    draw_panel_text(driver_name(page_choice_1), 0x22, 0x7c, 0, 100);
    draw_panel_text(driver_name(page_choice_2), 0x22, 0xae, 0, 100);
    if (0 <= page_choice_3) {
        draw_panel_text(driver_name(page_choice_3), 0x22, 0xe0, 0, 100);
    }
    else {
        LoadStringA(app_instance, 0x85c, &text_buffer, 0xff);
        the_fallback = &text_buffer;
        draw_panel_text(the_fallback, 0x22, 0xe0, 0, 100);
    }
    LoadStringA(app_instance, 0x2237, &text_buffer, 0xff);
    this_row1 = &text_buffer;
    draw_panel_text(this_row1, 0x56, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x2238, &text_buffer, 0xff);
    this_row2 = &text_buffer;
    draw_panel_text(this_row2, 0xb5, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x2239, &text_buffer, 0xff);
    row3_7 = &text_buffer;
    draw_panel_text(row3_7, 0x10b, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x223a, &text_buffer, 0xff);
    this_row_format = &text_buffer;
    sprintf(text_9, this_row_format, (unsigned int)(unsigned char)currency_glyph);
    draw_panel_text(text_9, 0x161, 0x54, 0, 0xdc);
    the_position = 0x36;
    text_colour = 0xb;
    for (the_loop = 0; the_loop < 3; the_loop = the_loop + 1) {
        the_position = the_position + 0x32;
        draw_money(&DAT_00717d80, *(unsigned int *)(&DAT_0069ec14 + (player_team * 0xe78 + 0) + the_loop * 4),
            0x16a, the_position, 0);
    }
    draw_insurance_costs();
}
