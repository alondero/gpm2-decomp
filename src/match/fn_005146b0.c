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
extern unsigned char DAT_0071be80;
extern unsigned int DAT_0071be90;
extern unsigned char *component_names;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int FUN_00487130(void);
int restore_area(int x, int y, int width, int height);
int rand();
int sprintf();

void FUN_005146b0(int redraw)
{
#pragma pack(push, 1)
    struct {
        char * slot6;
        char * slot5;
        char * slot4;
        char * slot3;
        char * slot7;
        char * slot2;
        char * slot1;
        char * slot0;
        unsigned int compound;
        char text [200];
    } _f;
#pragma pack(pop)

    if (redraw != 0) {
        restore_area(0x33, 0x195, 300, 0x30);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1c9c, &text_buffer, 0xff);
    _f.slot0 = &text_buffer;
    draw_text(_f.slot0, 0x33, 0x195, 0);
    text_colour = 0xb;
    if ((chassis[page_choice_1][page_choice_2].unknown_7c[9] & 8) == 8) {
        LoadStringA(app_instance, 0x3acb, &text_buffer, 0xff);
        _f.slot1 = &text_buffer;
        draw_text(_f.slot1, 0x6e, 0x1a5, 0);
    }
    else {
        if (DAT_0071be90 != -1) {
            LoadStringA(app_instance, 0x1c9e, &text_buffer, 0xff);
            _f.slot2 = &text_buffer;
            sprintf(_f.text, _f.slot2,
                (&component_names)[(unsigned char)(&DAT_0071be80)[DAT_0071be90]]);
            draw_text(_f.text, 0x6e, 0x1a5, 0);
            LoadStringA(app_instance, (rand() * 3) / 0x7fff + 0x896, &text_buffer, 0xff);
            _f.slot7 = &text_buffer;
            draw_text(_f.slot7, 0x6e, 0x1b5, 0);
        }
        else {
            _f.compound = (unsigned int)cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set].compound;
            if (FUN_00487130() != _f.compound) {
                if (_f.compound == 6) {
                    LoadStringA(app_instance, 0x3b68, &text_buffer, 0xff);
                    _f.slot3 = &text_buffer;
                    sprintf(_f.text, _f.slot3);
                }
                else {
                    LoadStringA(app_instance, 0x3b69, &text_buffer, 0xff);
                    _f.slot4 = &text_buffer;
                    sprintf(_f.text, _f.slot4);
                }
                draw_text(_f.text, 0x6e, 0x1a5, 0);
            }
            else {
                if (weather_now == 0) {
                    LoadStringA(app_instance, (int)weather_now + 0x21ca, &text_buffer, 0xff);
                    _f.slot5 = &text_buffer;
                    sprintf(_f.text, _f.slot5);
                }
                else {
                    LoadStringA(app_instance, (int)target_weather + 0x21ca, &text_buffer, 0xff);
                    _f.slot6 = &text_buffer;
                    sprintf(_f.text, _f.slot6);
                }
                draw_text(_f.text, 0x6e, 0x1a5, 0);
            }
        }
    }
    if (redraw != 0) {
        show_area(0x33, 0x195, 300, 0x30);
    }
}
