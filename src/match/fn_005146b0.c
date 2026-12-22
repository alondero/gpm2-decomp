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
extern unsigned char *PTR_s_Electrical_System_0071d330;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_00487130(void);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int rand();
int sprintf();

void FUN_005146b0(int param_1)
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
        unsigned int uVar2;
        char local_cc [200];
    } _f;
#pragma pack(pop)

    if (param_1 != 0) {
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
            sprintf(_f.local_cc, _f.slot2,
                (&PTR_s_Electrical_System_0071d330)[(unsigned char)(&DAT_0071be80)[DAT_0071be90]]);
            draw_text(_f.local_cc, 0x6e, 0x1a5, 0);
            LoadStringA(app_instance, (rand() * 3) / 0x7fff + 0x896, &text_buffer, 0xff);
            _f.slot7 = &text_buffer;
            draw_text(_f.slot7, 0x6e, 0x1b5, 0);
        }
        else {
            _f.uVar2 = (unsigned int)cars[page_choice_3].tyres[(unsigned int)cars[page_choice_3].tyre_set].compound;
            if (FUN_00487130() != _f.uVar2) {
                if (_f.uVar2 == 6) {
                    LoadStringA(app_instance, 0x3b68, &text_buffer, 0xff);
                    _f.slot3 = &text_buffer;
                    sprintf(_f.local_cc, _f.slot3);
                }
                else {
                    LoadStringA(app_instance, 0x3b69, &text_buffer, 0xff);
                    _f.slot4 = &text_buffer;
                    sprintf(_f.local_cc, _f.slot4);
                }
                draw_text(_f.local_cc, 0x6e, 0x1a5, 0);
            }
            else {
                if (weather_now == 0) {
                    LoadStringA(app_instance, (int)weather_now + 0x21ca, &text_buffer, 0xff);
                    _f.slot5 = &text_buffer;
                    sprintf(_f.local_cc, _f.slot5);
                }
                else {
                    LoadStringA(app_instance, (int)target_weather + 0x21ca, &text_buffer, 0xff);
                    _f.slot6 = &text_buffer;
                    sprintf(_f.local_cc, _f.slot6);
                }
                draw_text(_f.local_cc, 0x6e, 0x1a5, 0);
            }
        }
    }
    if (param_1 != 0) {
        show_area(0x33, 0x195, 300, 0x30);
    }
}
