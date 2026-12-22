// MATCH: exact
// Oracle function at virtual address 0x004a1580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"

extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern short focus_car;
extern short DAT_0066d26a;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int sprintf();
int strcpy();

void FUN_004a1580(void)
{
    struct {
        int ss;
        int cc;
        int vv;
        int ii;
        int ff;
        char local_48[68];
    } s;

    FUN_00427b70(0x1c, 0xb8, 0x82, 0xc, 0x28);
    FUN_00427b70(0xa8, 0xb8, 0x78, 0xc, 0x28);
    text_colour = 10;
    if (!(((focus_car + 0) < DAT_0066d26a) &&
        (cars[focus_car].lap_minutes != 9999))) {
        LoadStringA(app_instance, 0x1c05, &text_buffer, 0xff);
        s.ff = (int)&text_buffer;
        sprintf(s.local_48, s.ff);
    }
    else {
        if (cars[focus_car].laps_since_pit < 1) {
            LoadStringA(app_instance, 0x2671, &text_buffer, 0xff);
            s.ii = (int)&text_buffer;
            sprintf(s.local_48, s.ii);
        }
        else {
            LoadStringA(app_instance, 0x1c06, &text_buffer, 0xff);
            s.vv = (int)&text_buffer;
            sprintf(s.local_48, s.vv, (int)*(short *)(&DAT_00638818 + focus_car * 0xe),
                (int)*(short *)(&DAT_0063881a + focus_car * 0xe),
                (int)*(short *)(&DAT_0063881c + focus_car * 0xe));
        }
    }
    draw_text(s.local_48, 0xab, 0xb7, 0);
    if (cars[focus_car].best_minutes != 9999) {
        LoadStringA(app_instance, 0x1c07, &text_buffer, 0xff);
        s.cc = (int)&text_buffer;
        sprintf(s.local_48, s.cc, (int)cars[focus_car].best_minutes,
            (int)cars[focus_car].best_seconds,
            (int)cars[focus_car].best_fraction);
    }
    else {
        LoadStringA(app_instance, 0x1c08, &text_buffer, 0xff);
        s.ss = (int)&text_buffer;
        strcpy(s.local_48, s.ss);
    }
    draw_text(s.local_48, 0x1f, 0xb7, 0);
}
