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
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00403830(long param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
unsigned char * driver_name(int param_1);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);
int load_helmet(unsigned int param_1);
int FUN_00414700(unsigned int param_1, int param_2, int param_3);
int FUN_00429f90(void);
unsigned int FUN_0042ace0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int find_driver(unsigned int param_1, unsigned int param_2);
int sprintf();

void draw_team_drivers_page(void)
{
    struct {
        char *slot34;
        char *slot33;
        char *slot32;
        char *slot31;
        char *slot30;
        char *slot29;
        char *slot28;
        char *slot27;
        char *slot26;
        char *slot25;
        char *slot24;
        char *slot23;
        char *slot22;
        char *slot21;
        char *slot20;
        char *slot19;
        char *slot18;
        char *slot17;
        char *slot16;
        char *slot15;
        char *slot14;
        char *slot13;
        char *slot12;
        char *slot11;
        char *slot10;
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int rank;
        int x;
        int third;
        int chain;
        int second;
        int first;
        int accumulator;
        int xcache;
        unsigned char flag;
        char pad[3];
        int inner;
        char text[252];
        int outer;
    } f;

    f.outer = 0;
    f.first = find_driver(page_subject, 0) - 1;
    f.second = find_driver(page_subject, 1) - 1;
    f.third = find_driver(page_subject, 2) - 1;
    f.flag = 0;
    f.accumulator = 0;
    if (f.third <= 0) {
        f.flag = 1;
    }
    draw_page_background(6);
    FUN_00429f90();
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x131, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    draw_text(f.slot0, 10, 0x1a, 6);
    LoadStringA(app_instance, 0x132, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_text(f.slot1, 0xdf, 0x1a, 6);
    LoadStringA(app_instance, 0x133, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_text(f.slot2, 0x1b4, 0x19, 6);
    for (; f.outer < 3; f.outer++) {
        f.rank = f.first;
        f.x = 10;
        switch (f.outer) {
        case 1:
            f.rank = f.second;
            f.x = 0xdf;
            break;
        case 2:
            f.rank = f.third;
            f.x = 0x1b4;
            break;
        }
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x18e4, &text_buffer, 0xff);
        f.slot3 = &text_buffer;
        draw_text(f.slot3, f.x, 0xbb, 6);
        text_colour = 100;
        LoadStringA(app_instance, 0x18e5, &text_buffer, 0xff);
        f.slot4 = &text_buffer;
        draw_text(f.slot4, f.x, 0x3c, 0);
        LoadStringA(app_instance, 0x18e6, &text_buffer, 0xff);
        f.slot5 = &text_buffer;
        draw_text(f.slot5, f.x, 0x4b, 0);
        LoadStringA(app_instance, 0x18e7, &text_buffer, 0xff);
        f.slot6 = &text_buffer;
        draw_text(f.slot6, f.x, 0x5a, 0);
        LoadStringA(app_instance, 0x18e8, &text_buffer, 0xff);
        f.slot7 = &text_buffer;
        draw_text(f.slot7, f.x, 0x69, 0);
        LoadStringA(app_instance, 0x18e9, &text_buffer, 0xff);
        f.slot8 = &text_buffer;
        draw_text(f.slot8, f.x, 0x78, 0);
        LoadStringA(app_instance, 0x18ea, &text_buffer, 0xff);
        f.slot9 = &text_buffer;
        draw_text(f.slot9, f.x, 0x87, 0);
        LoadStringA(app_instance, 0x18eb, &text_buffer, 0xff);
        f.slot10 = &text_buffer;
        draw_text(f.slot10, f.x, 0x96, 0);
        LoadStringA(app_instance, 0x18ec, &text_buffer, 0xff);
        f.slot11 = &text_buffer;
        draw_text(f.slot11, f.x, 0xa5, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x18ed, &text_buffer, 0xff);
        f.slot12 = &text_buffer;
        draw_text(f.slot12, f.x, 0x12e, 6);
        text_colour = 100;
        LoadStringA(app_instance, 0x18ee, &text_buffer, 0xff);
        f.slot13 = &text_buffer;
        draw_text(f.slot13, f.x, 0x140, 0);
        LoadStringA(app_instance, 0x18ef, &text_buffer, 0xff);
        f.slot14 = &text_buffer;
        draw_text(f.slot14, f.x, 0x14f, 0);
        LoadStringA(app_instance, 0x18f0, &text_buffer, 0xff);
        f.slot15 = &text_buffer;
        draw_text(f.slot15, f.x, 0x15e, 0);
        LoadStringA(app_instance, 0x18f1, &text_buffer, 0xff);
        f.slot16 = &text_buffer;
        draw_text(f.slot16, f.x, 0x16d, 0);
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2780, &text_buffer, 0xff);
        f.slot17 = &text_buffer;
        sprintf(f.text, f.slot17, (short)current_year + 1);
        f.xcache = page_controls[f.outer + 4].right + 3;
        draw_text(f.text, f.xcache, 0x183, 0);
        text_colour = 0xb;
        FUN_00414700(page_subject, f.outer, 0);
        if (f.rank < 0) {
            LoadStringA(app_instance, 0x18f2, &text_buffer, 0xff);
            f.slot18 = &text_buffer;
            draw_text(f.slot18, f.x, 0x2d, 6);
        }
        else {
            text_colour = 100;
            LoadStringA(app_instance, 0x18f3, &text_buffer, 0xff);
            f.slot19 = &text_buffer;
            draw_text(f.slot19, f.x, 0xcd, 0);
            LoadStringA(app_instance, 0x18f4, &text_buffer, 0xff);
            f.slot20 = &text_buffer;
            draw_text(f.slot20, f.x, 0xdc, 0);
            LoadStringA(app_instance, 0x18f5, &text_buffer, 0xff);
            f.slot21 = &text_buffer;
            draw_text(f.slot21, f.x, 0xeb, 0);
            LoadStringA(app_instance, 0x18f6, &text_buffer, 0xff);
            f.slot22 = &text_buffer;
            draw_text(f.slot22, f.x, 0xfa, 0);
            LoadStringA(app_instance, 0x18f7, &text_buffer, 0xff);
            f.slot23 = &text_buffer;
            draw_text(f.slot23, f.x, 0x109, 0);
            LoadStringA(app_instance, 0x18f8, &text_buffer, 0xff);
            f.slot24 = &text_buffer;
            draw_text(f.slot24, f.x, 0x118, 0);
            LoadStringA(app_instance, 0x18f9, &text_buffer, 0xff);
            f.slot25 = &text_buffer;
            draw_text(f.slot25, f.x + 0x69, 0xcd, 0);
            LoadStringA(app_instance, 0x18fa, &text_buffer, 0xff);
            f.slot26 = &text_buffer;
            draw_text(f.slot26, f.x + 0x69, 0xdc, 0);
            LoadStringA(app_instance, 0x18fb, &text_buffer, 0xff);
            f.slot27 = &text_buffer;
            draw_text(f.slot27, f.x + 0x69, 0xeb, 0);
            LoadStringA(app_instance, 0x18fc, &text_buffer, 0xff);
            f.slot28 = &text_buffer;
            draw_text(f.slot28, f.x + 0x69, 0xfa, 0);
            LoadStringA(app_instance, 0x18fd, &text_buffer, 0xff);
            f.slot29 = &text_buffer;
            draw_text(f.slot29, f.x + 0x69, 0x109, 0);
            LoadStringA(app_instance, 0x18fe, &text_buffer, 0xff);
            f.slot30 = &text_buffer;
            draw_text(f.slot30, f.x + 0x69, 0x118, 0);
            f.x = f.x + 8;
            for (f.inner = 0; f.inner < 6; f.inner++) {
                if (4 < (char)(&DAT_006adb2b)[f.inner + f.rank * 0xae]) {
                    (&DAT_006adb2b)[f.inner + f.rank * 0xae] = 4;
                }
                if (4 < (char)(&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae]) {
                    (&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae] = 4;
                }
                draw_text((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[f.inner + f.rank * 0xae]],
                    f.x + 0x12, f.inner * 0xf + 0xcd, 0);
                draw_text((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[(f.inner + 6 + 0x40000000 - 0x40000000) + f.rank * 0xae]],
                    f.x + 0x76, f.inner * 0xf + 0xcd, 0);
            }
            text_colour = 0xb;
            f.x = f.x - 8;
            draw_text(driver_name(f.rank), f.x, 0x2d, 5);
            draw_number(drivers[f.rank].age, f.x + 0x1e, 0x3a, 3);
            if ((char)drivers[f.rank].absence_races != 0) {
                if (drivers[f.rank].absence_cause != 0) {
                    LoadStringA(app_instance, 0x235e, &text_buffer, 0xff);
                    f.slot31 = &text_buffer;
                    draw_text(f.slot31, f.x + 0x32, 0x3a, 3);
                }
                else {
                    LoadStringA(app_instance, 0x23b3, &text_buffer, 0xff);
                    f.slot32 = &text_buffer;
                    draw_text(f.slot32, f.x + 0x32, 0x3a, 3);
                }
            }
            draw_number(drivers[f.rank].races, f.x + 0x5f, 0x49, 3);
            draw_number(drivers[f.rank].wins, f.x + 0x5f, 0x58, 3);
            draw_number(drivers[f.rank].points, f.x + 0x5f, 0x67, 3);
            draw_number(drivers[f.rank].poles, f.x + 0x5f, 0x76, 3);
            draw_number(drivers[f.rank].fastest_laps, f.x + 0x5f, 0x85, 3);
            draw_number(drivers[f.rank].points_finishes, f.x + 0x5f, 0x94, 3);
            draw_number(drivers[f.rank].championships, f.x + 0x82, 0xa3, 3);
            FUN_0042ace0(f.rank, f.x + 0x78, 0x140, 0);
            f.accumulator = f.accumulator + (unsigned int)drivers[f.rank].salary;
            f.chain = draw_number(drivers[f.rank].contract_races_left, f.x + 0x78, 0x14f, 0);
            f.chain = draw_text(&DAT_00715cf0, f.chain, 0x14f, 0);
            draw_number(drivers[f.rank].contract_races, f.chain, 0x14f, 0);
            if (drivers[f.rank].race_bonus != 0) {
                FUN_00403830(drivers[f.rank].race_bonus, f.x + 0x78, 0x15e, 0);
            }
            else {
                LoadStringA(app_instance, 0x2672, &text_buffer, 0xff);
                f.slot33 = &text_buffer;
                draw_text(f.slot33, f.x + 0x78, 0x15e, 0);
            }
            if (drivers[f.rank].championship_bonus != 0) {
                FUN_00403830(drivers[f.rank].championship_bonus, f.x + 0x78, 0x16d, 0);
            }
            else {
                LoadStringA(app_instance, 0x2672, &text_buffer, 0xff);
                f.slot34 = &text_buffer;
                draw_text(f.slot34, f.x + 0x78, 0x16d, 0);
            }
            load_helmet(f.rank);
            draw_picture(0, f.x + 0x82, 0x2d, 0x40, 0x40, scratch_buffer);
            draw_picture(drivers[f.rank].country, f.x + 0x82, 0x73, 0x40, 0x20, graphics_buffer);
        }
    }
}
