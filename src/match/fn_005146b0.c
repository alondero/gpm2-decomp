// MATCH: exact
// Oracle function at virtual address 0x005146b0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "car.h"
#include "chassis.h"

extern int unused_0;
extern char weather_now;
extern char target_weather;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char damaged_components;
extern unsigned int chosen_repair;
extern unsigned char *component_names;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int compound_for_weather(void);
int restore_area(int x, int y, int width, int height);
int rand();
int sprintf();

void draw_driver_comments(int redraw)
{
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot7_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    unsigned int the_compound;
    char the_text[200];

    if (redraw != 0) {
        restore_area(0x33, 0x195, 300, 0x30);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c9c, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text(slot0_2, 0x33, 0x195, 0);
    text_colour = 0xb;
    if ((chassis[page_choice_1][page_choice_2].set_up_faults & 0x800) == 0x800) {
        LoadStringA(app_instance, 0x3acb, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        draw_text(slot1_2, 0x6e, 0x1a5, 0);
    }
    else {
        if (chosen_repair != -1) {
            LoadStringA(app_instance, 0x1c9e, &text_buffer, 0xff);
            slot2_2 = &text_buffer;
            sprintf(the_text, slot2_2,
                (&component_names)[(unsigned char)(&damaged_components)[chosen_repair]]);
            draw_text(the_text, 0x6e, 0x1a5, 0);
            LoadStringA(app_instance, (rand() * 3) / 0x7fff + 0x896, &text_buffer, 0xff);
            slot7_2 = &text_buffer;
            draw_text(slot7_2, 0x6e, 0x1b5, 0);
        }
        else {
            the_compound = (unsigned int)cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set].compound;
            if (compound_for_weather() != the_compound) {
                if (the_compound == 6) {
                    LoadStringA(app_instance, 0x3b68, &text_buffer, 0xff);
                    slot3_2 = &text_buffer;
                    sprintf(the_text, slot3_2);
                }
                else {
                    LoadStringA(app_instance, 0x3b69, &text_buffer, 0xff);
                    slot4_2 = &text_buffer;
                    sprintf(the_text, slot4_2);
                }
                draw_text(the_text, 0x6e, 0x1a5, 0);
            }
            else {
                if (weather_now == 0) {
                    LoadStringA(app_instance, (int)weather_now + 0x21ca, &text_buffer, 0xff);
                    slot5_2 = &text_buffer;
                    sprintf(the_text, slot5_2);
                }
                else {
                    LoadStringA(app_instance, (int)target_weather + 0x21ca, &text_buffer, 0xff);
                    slot6_2 = &text_buffer;
                    sprintf(the_text, slot6_2);
                }
                draw_text(the_text, 0x6e, 0x1a5, 0);
            }
        }
    }
    if (redraw != 0) {
        show_area(0x33, 0x195, 300, 0x30);
    }
}
