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
unsigned char * driver_name(int param_1);
int play_commentary(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00528070(int param_1, int param_2, unsigned int param_3);
int sprintf();
int strcpy();

void FUN_00528120(void)
{
    struct frame {
        int tt;
        int gg;
        int ww;
        int jj;
        int mm;
        int pp;
        int local_e0;
        int local_dc;
        int local_d8;
        int bVar1;
        int local_d0;
        char local_cc[200];
    } f;

    f.bVar1 = 0;
    f.local_cc[0] = 0;
    f.local_dc = 0;
    for (; (f.local_dc < 0xe && (!f.bVar1)); f.local_dc = f.local_dc + 1) {
        if (teams[f.local_dc].control == 1) {
            f.local_e0 = 0;
            for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
                f.local_d0 = (int)teams[f.local_dc].race_driver[f.local_e0];
                if (0 <= f.local_d0) {
                    if (((cars[f.local_d0].field_5a8 == 0) &&
                        (cars[f.local_d0].grid_slot < 0x1e)) &&
                        ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] == 2)) {
                        LoadStringA(app_instance, 0x2702, &text_buffer, 0xff);
                        f.pp = (int)&text_buffer;
                        sprintf(f.local_cc, f.pp, driver_name((int)cars[f.local_d0].driver));
                        cars[f.local_d0].field_5a8 = 1;
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.local_d0].field_5aa <
                        cars[f.local_d0].grid_slot) &&
                        (cars[f.local_d0].field_5aa != 9999)) {
                        LoadStringA(app_instance, 0x2706, &text_buffer, 0xff);
                        f.mm = (int)&text_buffer;
                        sprintf(f.local_cc, f.mm, driver_name((int)cars[f.local_d0].driver));
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.local_d0].grid_slot <
                        cars[f.local_d0].field_5aa) &&
                        (cars[f.local_d0].field_5aa != 9999)) {
                        LoadStringA(app_instance, 0x2705, &text_buffer, 0xff);
                        f.jj = (int)&text_buffer;
                        sprintf(f.local_cc, f.jj, driver_name((int)cars[f.local_d0].driver));
                        f.bVar1 = 1;
                    }
                    else {
                        if ((FUN_004c3230(0, (int)last_lap_times[f.local_d0].minutes,
                            (int)last_lap_times[f.local_d0].seconds,
                            (int)last_lap_times[f.local_d0].fraction, 0,
                            (int)cars[f.local_d0].field_5b0,
                            (int)cars[f.local_d0].field_5b2,
                            (int)cars[f.local_d0].field_5b4) != 0) &&
                            (cars[f.local_d0].field_5b0 != 9999) &&
                            (0 < cars[f.local_d0].lap) &&
                            ((&DAT_0066e54b)
                            [((((unsigned int)cars[f.local_d0].lap) - 1) * 3) * 4 +
                            f.local_d0 * 0x438] == 1)) {
                            LoadStringA(app_instance, 0x2704, &text_buffer, 0xff);
                            f.ww = (int)&text_buffer;
                            sprintf(f.local_cc, f.ww, driver_name((int)cars[f.local_d0].driver));
                            f.bVar1 = 1;
                        }
                    }
                    if ((cars[f.local_d0].grid_slot < 0x1e) &&
                        ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] != 0)) {
                        cars[f.local_d0].field_5aa =
                            cars[f.local_d0].grid_slot;
                        cars[f.local_d0].field_5b0 =
                            last_lap_times[f.local_d0].minutes;
                        cars[f.local_d0].field_5b2 =
                            last_lap_times[f.local_d0].seconds;
                        cars[f.local_d0].field_5b4 =
                            last_lap_times[f.local_d0].fraction;
                    }
                }
            }
        }
    }
    if ((3 < qualifying_count) && (qualifying_times[0].car != DAT_0064604a)) {
        LoadStringA(app_instance, 0x2707, &text_buffer, 0xff);
        f.gg = (int)&text_buffer;
        sprintf(f.local_cc, f.gg, driver_name((int)qualifying_times[0].driver));
        DAT_0064604a = qualifying_times[0].car;
        f.bVar1 = 1;
        play_commentary(0x49, 0, 9, (int)(char)drivers[qualifying_times[0].driver].id, 0, 0, 0);
    }
    for (f.local_dc = 0; (f.local_dc < 0xe && (!f.bVar1)); f.local_dc = f.local_dc + 1) {
        if (teams[f.local_dc].control == 1) {
            f.local_e0 = 0;
            for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
                f.local_d0 = (int)teams[f.local_dc].race_driver[f.local_e0];
                if ((0 <= f.local_d0) &&
                    ((cars[f.local_d0].grid_slot < 0x1e &&
                    ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] != 0)))) {
                    for (f.local_d8 = 0; f.local_d8 < cars[f.local_d0].grid_slot;
                        f.local_d8 = f.local_d8 + 1) {
                        if ((teams[qualifying_times[f.local_d8].team].control == 0) &&
                            (cars[f.local_d0].field_5b8[qualifying_times[f.local_d8].car] == 0)) {
                            cars[f.local_d0].field_5b8[qualifying_times[f.local_d8].car] = 1;
                            LoadStringA(app_instance, 0x2703, &text_buffer, 0xff);
                            f.tt = (int)&text_buffer;
                            sprintf(f.local_cc, f.tt, driver_name((int)qualifying_times[f.local_d8].driver),
                                driver_name((int)cars[f.local_d0].driver));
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
    if ((f.bVar1) && (f.local_cc[0] != 0)) {
        strcpy(&DAT_00661140, f.local_cc);
        FUN_00528070(f.local_d0, 0x1b, 0);
    }
}
