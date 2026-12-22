// MATCH: exact
// Oracle function at virtual address 0x00528120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "result.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern short DAT_0064604a;
extern char DAT_00661140;
extern unsigned char DAT_0066e54b;
extern short DAT_006b1cb2;
extern short qualifying_count;
extern char text_buffer;
extern int app_instance;
unsigned char * driver_name(int driver);
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00528070(int record, int param_2, unsigned int param_3);
int sprintf();
int strcpy();

void FUN_00528120(void)
{
    struct frame {
        int format;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int format_6;
        int i;
        int team;
        int j;
        int bVar1;
        int car;
        char text[200];
    } f;

    f.bVar1 = 0;
    f.text[0] = 0;
    f.team = 0;
    for (; (f.team < 0xe && (!f.bVar1)); f.team = f.team + 1) {
        if (teams[f.team].control == 1) {
            f.i = 0;
            for (; (f.i < 3 && (!f.bVar1)); f.i = f.i + 1) {
                f.car = (int)teams[f.team].race_driver[f.i];
                if (0 <= f.car) {
                    if (((cars[f.car].field_5a8 == 0) &&
                        (cars[f.car].grid_slot < 0x1e)) &&
                        ((&DAT_006b1cb2)[cars[f.car].grid_slot * 0xd] == 2)) {
                        LoadStringA(app_instance, 0x2702, &text_buffer, 0xff);
                        f.format_6 = (int)&text_buffer;
                        sprintf(f.text, f.format_6, driver_name((int)cars[f.car].driver));
                        cars[f.car].field_5a8 = 1;
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.car].field_5aa <
                        cars[f.car].grid_slot) &&
                        (cars[f.car].field_5aa != 9999)) {
                        LoadStringA(app_instance, 0x2706, &text_buffer, 0xff);
                        f.format_5 = (int)&text_buffer;
                        sprintf(f.text, f.format_5, driver_name((int)cars[f.car].driver));
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.car].grid_slot <
                        cars[f.car].field_5aa) &&
                        (cars[f.car].field_5aa != 9999)) {
                        LoadStringA(app_instance, 0x2705, &text_buffer, 0xff);
                        f.format_4 = (int)&text_buffer;
                        sprintf(f.text, f.format_4, driver_name((int)cars[f.car].driver));
                        f.bVar1 = 1;
                    }
                    else {
                        if ((FUN_004c3230(0, (int)last_lap_times[f.car].minutes,
                            (int)last_lap_times[f.car].seconds,
                            (int)last_lap_times[f.car].fraction, 0,
                            (int)cars[f.car].field_5b0,
                            (int)cars[f.car].field_5b2,
                            (int)cars[f.car].field_5b4) != 0) &&
                            (cars[f.car].field_5b0 != 9999) &&
                            (0 < cars[f.car].lap) &&
                            ((&DAT_0066e54b)
                            [((((unsigned int)cars[f.car].lap) - 1) * 3) * 4 +
                            f.car * 0x438] == 1)) {
                            LoadStringA(app_instance, 0x2704, &text_buffer, 0xff);
                            f.format_3 = (int)&text_buffer;
                            sprintf(f.text, f.format_3, driver_name((int)cars[f.car].driver));
                            f.bVar1 = 1;
                        }
                    }
                    if ((cars[f.car].grid_slot < 0x1e) &&
                        ((&DAT_006b1cb2)[cars[f.car].grid_slot * 0xd] != 0)) {
                        cars[f.car].field_5aa =
                            cars[f.car].grid_slot;
                        cars[f.car].field_5b0 =
                            last_lap_times[f.car].minutes;
                        cars[f.car].field_5b2 =
                            last_lap_times[f.car].seconds;
                        cars[f.car].field_5b4 =
                            last_lap_times[f.car].fraction;
                    }
                }
            }
        }
    }
    if ((3 < qualifying_count) && (qualifying_times[0].car != DAT_0064604a)) {
        LoadStringA(app_instance, 0x2707, &text_buffer, 0xff);
        f.format_2 = (int)&text_buffer;
        sprintf(f.text, f.format_2, driver_name((int)qualifying_times[0].driver));
        DAT_0064604a = qualifying_times[0].car;
        f.bVar1 = 1;
        play_commentary(0x49, 0, 9, (int)(char)drivers[qualifying_times[0].driver].id, 0, 0, 0);
    }
    for (f.team = 0; (f.team < 0xe && (!f.bVar1)); f.team = f.team + 1) {
        if (teams[f.team].control == 1) {
            f.i = 0;
            for (; (f.i < 3 && (!f.bVar1)); f.i = f.i + 1) {
                f.car = (int)teams[f.team].race_driver[f.i];
                if ((0 <= f.car) &&
                    ((cars[f.car].grid_slot < 0x1e &&
                    ((&DAT_006b1cb2)[cars[f.car].grid_slot * 0xd] != 0)))) {
                    for (f.j = 0; f.j < cars[f.car].grid_slot;
                        f.j = f.j + 1) {
                        if ((teams[qualifying_times[f.j].team].control == 0) &&
                            (cars[f.car].field_5b8[qualifying_times[f.j].car] == 0)) {
                            cars[f.car].field_5b8[qualifying_times[f.j].car] = 1;
                            LoadStringA(app_instance, 0x2703, &text_buffer, 0xff);
                            f.format = (int)&text_buffer;
                            sprintf(f.text, f.format, driver_name((int)qualifying_times[f.j].driver),
                                driver_name((int)cars[f.car].driver));
                            f.bVar1 = 1;
                        }
                    }
                }
            }
        }
        else {
            break;
        }
    }
    if ((f.bVar1) && (f.text[0] != 0)) {
        strcpy(&DAT_00661140, f.text);
        FUN_00528070(f.car, 0x1b, 0);
    }
}
