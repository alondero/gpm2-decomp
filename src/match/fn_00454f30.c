// MATCH: exact
// Oracle function at virtual address 0x00454f30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#undef strlen
#undef strrchr
#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_0069f16c;
extern char DAT_006b47ae;
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern unsigned char part_count;
extern unsigned char *component_names;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
void draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int newest_part(int team, int component);
int sprintf();
int strcpy();
size_t strlen();
int strrchr();

void draw_component(int component)
{
    char *pc_2;
    int scan_2;
    int the_yrow;
    int first_k;
    int the_second;
    int signwidth_a;
    int savedcolor_8;
    int the_zero;
    int offer_3;
    int row_l;
    int otherrank_2;
    int scan2_3;
    int this_halfwidth;
    int the_rank;
    struct {
        char sign;
        char signnul;
        unsigned char pad_sign[2];
    } the_record;
    char this_text[40];
    int unused15;

    the_record.sign = 0;
    the_record.signnul = 0;
    unused15 = 0xf;
    if (component < 0xb) {
        row_l = component + 5;
        text_colour = 0xb;
    }
    else {
        row_l = component - 6;
        text_colour = 0xb;
    }
    if (((component == 9) || (component == 8)) || (component == 0x10)) {
    }
    else {
        if (component == 10) {
            text_colour = 0xb;
            row_l = row_l - 2;
        }
        strcpy(this_text, (&component_names)[component]);
        draw_text(this_text,
            (page_controls[row_l].left + 0x1e) - (text_width((int)this_text, 0) >> 1),
            page_controls[row_l].top - 0xe, 0);
        if (page_context != 6) {
            otherrank_2 = fitted_part(page_choice_1, page_choice_2, component, 0, 2);
            sprintf(this_text, "%s", part_name(page_choice_1, page_choice_2, component, otherrank_2, (unsigned int *)&the_rank));
        }
        else {
            offer_3 = newest_part(page_choice_1, component);
            sprintf(this_text, "%s", part_name(0, 0, component, offer_3, (unsigned int *)&the_rank));
        }
        if ((0xc < strlen(this_text)) && (strrchr(this_text, 0x20) != (char *)0x0)) {
            pc_2 = strrchr(this_text, 0x20);
            *pc_2 = 0;
        }
        this_halfwidth = text_width((int)this_text, 0) >> 1;
        if (((page_context == 0) || (page_context == 6)) &&
            ((player_team != page_choice_1 && (component != 10)))) {
            savedcolor_8 = (int)text_colour;
            the_zero = 0;
            the_yrow = page_controls[row_l].bottom;
            if (page_context == 6) {
                the_rank = newest_part((int)player_team, component);
                otherrank_2 = newest_part(page_choice_1, component);
            }
            else {
                part_name((int)player_team, page_choice_2, component, 0, (unsigned int *)&the_rank);
                for (scan_2 = 0; (int)scan_2 < (int)(unsigned int)(unsigned char)(&part_count)[component]; scan_2 = scan_2 + 1) {
                    if (teams[(int)player_team].part_owned[component][(unsigned int)scan_2] == the_rank) break;
                }
                the_rank = scan_2;
                part_name(page_choice_1, page_choice_2, component, 0, (unsigned int *)&otherrank_2);
                for (scan_2 = 0; (int)scan_2 < (int)(unsigned int)(unsigned char)(&part_count)[component]; scan_2 = scan_2 + 1) {
                    if (teams[page_choice_1].part_owned[component][(unsigned int)scan_2] == otherrank_2) break;
                }
                otherrank_2 = scan_2;
            }
            first_k = part_rating((int)player_team, component, the_rank);
            the_second = part_rating(page_choice_1, component, otherrank_2);
            if (first_k == the_second) {
                the_record.sign = 0x3d;
            }
            else if (first_k < the_second) {
                the_record.sign = 0x2b;
            }
            else if (the_second < first_k) {
                the_record.sign = 0x2d;
            }
            signwidth_a = text_width((int)&the_record.sign, the_zero);
            text_colour = 10;
            draw_text(&the_record.sign,
                ((page_controls[row_l].left + 0x1e) - (signwidth_a + this_halfwidth + 2)) + 1,
                the_yrow, the_zero);
            draw_text(&the_record.sign, page_controls[row_l].left + this_halfwidth + 0x21, the_yrow, the_zero);
            text_colour = 0xdc;
            draw_text(&the_record.sign,
                (page_controls[row_l].left + 0x1e) - (signwidth_a + this_halfwidth + 2),
                the_yrow - 1, the_zero);
            draw_text(&the_record.sign, page_controls[row_l].left + this_halfwidth + 0x20, the_yrow - 1, the_zero);
            text_colour = (char)savedcolor_8;
        }
        draw_text(this_text, (page_controls[row_l].left + 0x1e) - this_halfwidth,
            page_controls[row_l].bottom - 1, 0);
        if ((component != 10) && (page_context != 6)) {
            draw_bar(page_controls[row_l].left - 6,
                page_controls[row_l].bottom + 0xe, 0x44, 8,
                (int)((short (*)[3][0x48])&DAT_006b47ae)[page_choice_1][page_choice_2][component], 100, 4);
            part_name(page_choice_1, page_choice_2, component, 0, (unsigned int *)&the_rank);
            for (scan2_3 = 0; (int)scan2_3 < 0x10; scan2_3 = scan2_3 + 1) {
                if (((unsigned char (*)[0x10])(&DAT_0069f16c + page_choice_1 * 0xe78 + scan2_3))[component][0] == the_rank) break;
            }
            the_rank = scan2_3;
            the_rank = part_rating(page_choice_1, component, the_rank) / 10;
            the_rank = (the_rank < 9 ? the_rank : 9) > 0 ? (the_rank < 9 ? the_rank : 9) : 0;
            draw_shadowed_picture(the_rank, page_controls[row_l].left - 7,
                page_controls[row_l].top, 5, 0x2c, page_button_pictures + 0xe2e0);
        }
    }
}
