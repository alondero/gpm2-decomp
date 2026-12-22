// MATCH: exact
// STUCK: 3 masked diffs remain, all one shape: the clamp index subtraction. Best spelling `(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae` reproduces everything except oracle emits `sub eax, edx` AFTER the lea chain (edx = rank copy reused), ours emits `sub eax, [rank]` before the chain. Written order X+chain-rank fixes sub position but breaks inner-first evaluation (24 diffs) or, with (X)*1 weight, breaks memory-operand folding of ecx (9 diffs). ~60 variants tried; likely needs an emitter-order mechanism not yet understood. Accumulator shape FIXED via unsigned product type.
// Oracle function at virtual address 0x004134c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "driver.h"

extern unsigned char DAT_006adb2b;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int page_subject;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned char DAT_00715cf0;
extern unsigned short current_year;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_grouped_number(long number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int load_helmet(unsigned int driver);
int draw_signed_driver(unsigned int team, int seat, int redraw);
int draw_negotiation_strip(void);
unsigned int draw_driver_salary(int driver, unsigned int x, unsigned int y, int param_4);
int find_driver(unsigned int team, unsigned int seat);
int sprintf();

void draw_team_drivers_page(void)
{
    char *this_slot34;
    char *this_slot33;
    char *this_slot32;
    char *slot31_3;
    char *slot30_3;
    char *slot29_2;
    char *slot28_2;
    char *slot27_2;
    char *this_slot26;
    char *this_slot25;
    char *slot24_2;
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
    int rank_4;
    int k;
    int third_4;
    int chain_2;
    int second_2;
    int first_6;
    int the_accumulator;
    int the_xcache;
    unsigned char this_flag;
    int inner_3;
    char this_text[252];
    int outer_2;

    outer_2 = 0;
    first_6 = find_driver(page_subject, 0) - 1;
    second_2 = find_driver(page_subject, 1) - 1;
    third_4 = find_driver(page_subject, 2) - 1;
    this_flag = 0;
    the_accumulator = 0;
    if (third_4 <= 0) {
        this_flag = 1;
    }
    draw_page_background(6);
    draw_negotiation_strip();
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x131, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text(slot0_2, 10, 0x1a, 6);
    LoadStringA(app_instance, 0x132, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_text(slot1_2, 0xdf, 0x1a, 6);
    LoadStringA(app_instance, 0x133, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_text(slot2_2, 0x1b4, 0x19, 6);
    for (; outer_2 < 3; outer_2++) {
        rank_4 = first_6;
        k = 10;
        switch (outer_2) {
        case 1:
            rank_4 = second_2;
            k = 0xdf;
            break;
        case 2:
            rank_4 = third_4;
            k = 0x1b4;
            break;
        }
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x18e4, &text_buffer, 0xff);
        slot3_2 = &text_buffer;
        draw_text(slot3_2, k, 0xbb, 6);
        text_colour = 100;
        LoadStringA(app_instance, 0x18e5, &text_buffer, 0xff);
        slot4_2 = &text_buffer;
        draw_text(slot4_2, k, 0x3c, 0);
        LoadStringA(app_instance, 0x18e6, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        draw_text(slot5_2, k, 0x4b, 0);
        LoadStringA(app_instance, 0x18e7, &text_buffer, 0xff);
        slot6_2 = &text_buffer;
        draw_text(slot6_2, k, 0x5a, 0);
        LoadStringA(app_instance, 0x18e8, &text_buffer, 0xff);
        slot7_2 = &text_buffer;
        draw_text(slot7_2, k, 0x69, 0);
        LoadStringA(app_instance, 0x18e9, &text_buffer, 0xff);
        this_slot8 = &text_buffer;
        draw_text(this_slot8, k, 0x78, 0);
        LoadStringA(app_instance, 0x18ea, &text_buffer, 0xff);
        slot9_2 = &text_buffer;
        draw_text(slot9_2, k, 0x87, 0);
        LoadStringA(app_instance, 0x18eb, &text_buffer, 0xff);
        slot10_2 = &text_buffer;
        draw_text(slot10_2, k, 0x96, 0);
        LoadStringA(app_instance, 0x18ec, &text_buffer, 0xff);
        slot11_2 = &text_buffer;
        draw_text(slot11_2, k, 0xa5, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x18ed, &text_buffer, 0xff);
        slot12_2 = &text_buffer;
        draw_text(slot12_2, k, 0x12e, 6);
        text_colour = 100;
        LoadStringA(app_instance, 0x18ee, &text_buffer, 0xff);
        slot13_2 = &text_buffer;
        draw_text(slot13_2, k, 0x140, 0);
        LoadStringA(app_instance, 0x18ef, &text_buffer, 0xff);
        slot14_2 = &text_buffer;
        draw_text(slot14_2, k, 0x14f, 0);
        LoadStringA(app_instance, 0x18f0, &text_buffer, 0xff);
        slot15_2 = &text_buffer;
        draw_text(slot15_2, k, 0x15e, 0);
        LoadStringA(app_instance, 0x18f1, &text_buffer, 0xff);
        slot16_2 = &text_buffer;
        draw_text(slot16_2, k, 0x16d, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2780, &text_buffer, 0xff);
        slot17_2 = &text_buffer;
        sprintf(this_text, slot17_2, (short)current_year + 1);
        the_xcache = page_controls[outer_2 + 4].right + 3;
        draw_text(this_text, the_xcache, 0x183, 0);
        text_colour = 0xb;
        draw_signed_driver(page_subject, outer_2, 0);
        if (rank_4 < 0) {
            LoadStringA(app_instance, 0x18f2, &text_buffer, 0xff);
            slot18_2 = &text_buffer;
            draw_text(slot18_2, k, 0x2d, 6);
        }
        else {
            text_colour = 100;
            LoadStringA(app_instance, 0x18f3, &text_buffer, 0xff);
            this_slot19 = &text_buffer;
            draw_text(this_slot19, k, 0xcd, 0);
            LoadStringA(app_instance, 0x18f4, &text_buffer, 0xff);
            slot20_2 = &text_buffer;
            draw_text(slot20_2, k, 0xdc, 0);
            LoadStringA(app_instance, 0x18f5, &text_buffer, 0xff);
            slot21_2 = &text_buffer;
            draw_text(slot21_2, k, 0xeb, 0);
            LoadStringA(app_instance, 0x18f6, &text_buffer, 0xff);
            slot22_2 = &text_buffer;
            draw_text(slot22_2, k, 0xfa, 0);
            LoadStringA(app_instance, 0x18f7, &text_buffer, 0xff);
            slot23_2 = &text_buffer;
            draw_text(slot23_2, k, 0x109, 0);
            LoadStringA(app_instance, 0x18f8, &text_buffer, 0xff);
            slot24_2 = &text_buffer;
            draw_text(slot24_2, k, 0x118, 0);
            LoadStringA(app_instance, 0x18f9, &text_buffer, 0xff);
            this_slot25 = &text_buffer;
            draw_text(this_slot25, k + 0x69, 0xcd, 0);
            LoadStringA(app_instance, 0x18fa, &text_buffer, 0xff);
            this_slot26 = &text_buffer;
            draw_text(this_slot26, k + 0x69, 0xdc, 0);
            LoadStringA(app_instance, 0x18fb, &text_buffer, 0xff);
            slot27_2 = &text_buffer;
            draw_text(slot27_2, k + 0x69, 0xeb, 0);
            LoadStringA(app_instance, 0x18fc, &text_buffer, 0xff);
            slot28_2 = &text_buffer;
            draw_text(slot28_2, k + 0x69, 0xfa, 0);
            LoadStringA(app_instance, 0x18fd, &text_buffer, 0xff);
            slot29_2 = &text_buffer;
            draw_text(slot29_2, k + 0x69, 0x109, 0);
            LoadStringA(app_instance, 0x18fe, &text_buffer, 0xff);
            slot30_3 = &text_buffer;
            draw_text(slot30_3, k + 0x69, 0x118, 0);
            k = k + 8;
            for (inner_3 = 0; inner_3 < 6; inner_3++) {
                if (4 < (char)(&DAT_006adb2b)[inner_3 + rank_4 * 0xae]) {
                    (&DAT_006adb2b)[inner_3 + rank_4 * 0xae] = 4;
                }
                if (4 < (char)(&DAT_006adb2b)[(inner_3 + 6 + 0x40000000 - 0x40000000) + rank_4 * 0xae]) {
                    (&DAT_006adb2b)[(inner_3 + 6 + 0x40000000 - 0x40000000) + rank_4 * 0xae] = 4;
                }
                draw_text((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[inner_3 + rank_4 * 0xae]],
                    k + 0x12, inner_3 * 0xf + 0xcd, 0);
                draw_text((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[(inner_3 + 6 + 0x40000000 - 0x40000000) + rank_4 * 0xae]],
                    k + 0x76, inner_3 * 0xf + 0xcd, 0);
            }
            text_colour = 0xb;
            k = k - 8;
            draw_text(driver_name(rank_4), k, 0x2d, 5);
            draw_number(drivers[rank_4].age, k + 0x1e, 0x3a, 3);
            if ((char)drivers[rank_4].absence_races != 0) {
                if (drivers[rank_4].absence_cause != 0) {
                    LoadStringA(app_instance, 0x235e, &text_buffer, 0xff);
                    slot31_3 = &text_buffer;
                    draw_text(slot31_3, k + 0x32, 0x3a, 3);
                }
                else {
                    LoadStringA(app_instance, 0x23b3, &text_buffer, 0xff);
                    this_slot32 = &text_buffer;
                    draw_text(this_slot32, k + 0x32, 0x3a, 3);
                }
            }
            draw_number(drivers[rank_4].races, k + 0x5f, 0x49, 3);
            draw_number(drivers[rank_4].wins, k + 0x5f, 0x58, 3);
            draw_number(drivers[rank_4].points, k + 0x5f, 0x67, 3);
            draw_number(drivers[rank_4].poles, k + 0x5f, 0x76, 3);
            draw_number(drivers[rank_4].fastest_laps, k + 0x5f, 0x85, 3);
            draw_number(drivers[rank_4].points_finishes, k + 0x5f, 0x94, 3);
            draw_number(drivers[rank_4].championships, k + 0x82, 0xa3, 3);
            draw_driver_salary(rank_4, k + 0x78, 0x140, 0);
            the_accumulator = the_accumulator + (unsigned int)drivers[rank_4].salary;
            chain_2 = draw_number(drivers[rank_4].contract_races_left, k + 0x78, 0x14f, 0);
            chain_2 = draw_text(&DAT_00715cf0, chain_2, 0x14f, 0);
            draw_number(drivers[rank_4].contract_races, chain_2, 0x14f, 0);
            if (drivers[rank_4].race_bonus != 0) {
                draw_grouped_number(drivers[rank_4].race_bonus, k + 0x78, 0x15e, 0);
            }
            else {
                LoadStringA(app_instance, 0x2672, &text_buffer, 0xff);
                this_slot33 = &text_buffer;
                draw_text(this_slot33, k + 0x78, 0x15e, 0);
            }
            if (drivers[rank_4].championship_bonus != 0) {
                draw_grouped_number(drivers[rank_4].championship_bonus, k + 0x78, 0x16d, 0);
            }
            else {
                LoadStringA(app_instance, 0x2672, &text_buffer, 0xff);
                this_slot34 = &text_buffer;
                draw_text(this_slot34, k + 0x78, 0x16d, 0);
            }
            load_helmet(rank_4);
            draw_picture(0, k + 0x82, 0x2d, 0x40, 0x40, scratch_buffer);
            draw_picture(drivers[rank_4].country, k + 0x82, 0x73, 0x40, 0x20, graphics_buffer);
        }
    }
}
