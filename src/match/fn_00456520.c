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
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004568d0(int param_1);
int FUN_0045b510(int param_1, int param_2, int param_3);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();
int strcpy();

void FUN_00456520(int param_1, int param_2)
{
    struct frame {
        int cached_385_else;
        int cached_12e0;
        int cached_385_if;
        int cached_384;
        int merged_temp;
        unsigned int uVar1;
        int table_value;
        char local_60 [40];
        unsigned int local_38;
        char *local_34;
        unsigned int local_30;
        char local_2c [40];
    } f;

    if (param_2 != 0) {
        shade_area(panel_x + 0x14, ((param_1 * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12, 0x700);
    }
    f.uVar1 = (unsigned int)(unsigned char)(&DAT_0069f16c)[((player_team * 0xe78 + param_1) * 1) + page_choice_3 * 0x10];
    if (f.uVar1 != 0x10) {
        f.local_34 = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, f.uVar1, &f.local_38);
        if (*f.local_34 != '-') {
            f.table_value = *(int *)(&DAT_006b2250 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6);
            if (f.table_value == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                f.cached_384 = (int)&text_buffer;
                strcpy(f.local_60, (char *)f.cached_384);
            }
            else {
                strcpy(f.local_60, (char *)prefixed_money_text(&DAT_00717818, f.table_value));
            }
            if (*(char *)((int)&newest_legal_part + page_choice_3) < param_1) {
                f.local_30 = 100;
            }
            else {
                f.local_30 = 0xb;
            }
            if (f.uVar1 == f.local_38) {
                f.local_30 = 0xdc;
            }
            draw_panel_text(f.local_34, 0x14, param_1 * 0x12 + 0x32, 0, f.local_30);
            if (page_choice_3 == 10) {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                f.cached_385_if = (int)&text_buffer;
                sprintf(f.local_2c, (char *)f.cached_385_if,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6));
                draw_panel_text(f.local_2c, 0xe6, param_1 * 0x12 + 0x32, 0, f.local_30);
                draw_panel_text(f.local_60, 0x6e, param_1 * 0x12 + 0x32, 0, f.local_30);
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                f.cached_12e0 = (int)&text_buffer;
                sprintf(f.local_2c, (char *)f.cached_12e0, FUN_004568d0((unsigned int)(unsigned char)s_str_00718770[param_1]));
                draw_panel_text(f.local_2c, 0xaa, param_1 * 0x12 + 0x32, 0, f.local_30);
            }
            else {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                f.cached_385_else = (int)&text_buffer;
                sprintf(f.local_2c, (char *)f.cached_385_else,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + f.uVar1) * 6));
                draw_panel_text(f.local_2c, 0x104, param_1 * 0x12 + 0x32, 0, f.local_30);
                draw_panel_text(f.local_60, 0x82, param_1 * 0x12 + 0x32, 0, f.local_30);
                f.merged_temp = FUN_0045b510(page_choice_1, page_choice_3, param_1);
                sprintf(f.local_2c, s__d____0071781c, f.merged_temp);
                draw_panel_text(f.local_2c, 200, param_1 * 0x12 + 0x32, 0, f.local_30);
            }
        }
    }
    if (param_2 != 0) {
        show_area(panel_x + 0x14, ((param_1 * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12);
    }
}
