// MATCH: exact
// Oracle function at virtual address 0x00456520.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char newest_legal_part;
extern char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b2254;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int panel_x;
extern int app_instance;
extern char DAT_00717818;
extern char s__d____0071781c[];
extern char s_str_00718770[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_004568d0(int param_1);
int FUN_0045b510(int team, int component, int other_part);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();
int strcpy();

void FUN_00456520(int part, int redraw)
{
    struct frame {
        int cached_385_else;
        int cached_12e0;
        int cached_385_if;
        int cached_384;
        int merged_temp;
        unsigned int uVar1;
        int table_value;
        char text [40];
        unsigned int part;
        char *name;
        unsigned int colour;
        char text_2 [40];
    } f;

    if (redraw != 0) {
        shade_area(panel_x + 0x14, ((part * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12, 0x700);
    }
    f.uVar1 = (unsigned int)(unsigned char)(&DAT_0069f16c)[((player_team * 0xe78 + part) * 1) + page_choice_3 * 0x10];
    if (f.uVar1 != 0x10) {
        f.name = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, f.uVar1, &f.part);
        if (*f.name != '-') {
            f.table_value = *(int *)(&DAT_006b2250 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6);
            if (f.table_value == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                f.cached_384 = (int)&text_buffer;
                strcpy(f.text, (char *)f.cached_384);
            }
            else {
                strcpy(f.text, (char *)prefixed_money_text(&DAT_00717818, f.table_value));
            }
            if (*(char *)((int)&newest_legal_part + page_choice_3) < part) {
                f.colour = 100;
            }
            else {
                f.colour = 0xb;
            }
            if (f.uVar1 == f.part) {
                f.colour = 0xdc;
            }
            draw_panel_text(f.name, 0x14, part * 0x12 + 0x32, 0, f.colour);
            if (page_choice_3 == 10) {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                f.cached_385_if = (int)&text_buffer;
                sprintf(f.text_2, (char *)f.cached_385_if,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6));
                draw_panel_text(f.text_2, 0xe6, part * 0x12 + 0x32, 0, f.colour);
                draw_panel_text(f.text, 0x6e, part * 0x12 + 0x32, 0, f.colour);
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.cached_12e0 = (int)&text_buffer;
                sprintf(f.text_2, (char *)f.cached_12e0, FUN_004568d0((unsigned int)(unsigned char)s_str_00718770[part]));
                draw_panel_text(f.text_2, 0xaa, part * 0x12 + 0x32, 0, f.colour);
            }
            else {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                f.cached_385_else = (int)&text_buffer;
                sprintf(f.text_2, (char *)f.cached_385_else,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6));
                draw_panel_text(f.text_2, 0x104, part * 0x12 + 0x32, 0, f.colour);
                draw_panel_text(f.text, 0x82, part * 0x12 + 0x32, 0, f.colour);
                f.merged_temp = FUN_0045b510(page_choice_1, page_choice_3, part);
                sprintf(f.text_2, s__d____0071781c, f.merged_temp);
                draw_panel_text(f.text_2, 200, part * 0x12 + 0x32, 0, f.colour);
            }
        }
    }
    if (redraw != 0) {
        show_area(panel_x + 0x14, ((part * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12);
    }
}
