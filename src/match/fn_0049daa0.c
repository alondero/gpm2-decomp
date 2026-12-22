// MATCH: exact
// Oracle function at virtual address 0x0049daa0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"
#include "team.h"

extern short DAT_00638cf0;
extern char team_names;
extern char text_buffer;
extern int app_instance;
extern char DAT_00718948;
extern char s___2d___2d___3d_0071894c[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
unsigned char * driver_name(int param_1);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004f5fd0(void);
int sprintf();
int strcpy();

void FUN_0049daa0(void)
{
    struct {
        int cache;
        int driver;
        int dead;
        int y;
        char text[100];
        int loop;
    } f;

    f.dead = (int)DAT_00638cf0;
    f.y = 0x20;
    for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
        f.driver = (int)teams[DAT_00638cf0].race_driver[f.loop];
        if (f.driver >= 0) {
            f.y = f.y + 0xf;
            FUN_00427b70(0x1e, f.y, 0x104, 0xf, 0xb);
            draw_text(driver_name((int)cars[f.driver].driver), 0x2e, f.y, 0);
            draw_text(&team_names +
                (unsigned int)teams[cars[f.driver].team].name * 0x14, 0x9f,
                f.y, 0);
            if (cars[f.driver].qualifying_minutes == 9999) {
                LoadStringA(app_instance, 0x2672, &text_buffer, 0xff);
                f.cache = (int)&text_buffer;
                strcpy(f.text, f.cache);
                draw_text(&DAT_00718948, 0x21, f.y, 0);
            }
            else {
                draw_number(cars[f.driver].grid_slot + 1, 0x21, f.y, 0);
                sprintf(f.text, s___2d___2d___3d_0071894c,
                    (int)cars[f.driver].qualifying_minutes,
                    (int)cars[f.driver].qualifying_seconds,
                    (int)cars[f.driver].qualifying_fraction);
            }
            draw_text(f.text, 0xd8, f.y, 0);
        }
    }
    FUN_004f5fd0();
}
