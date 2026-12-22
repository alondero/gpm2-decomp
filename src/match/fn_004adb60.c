// MATCH: exact
// Oracle function at virtual address 0x004adb60.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strncmp strncmp_hidden
#include <windows.h>
#undef strcpy
#undef strncmp
#include "engine.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char DAT_0061b270;
extern unsigned char engine_capacity;
extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char driver_names;
extern unsigned char commercial_manager_names;
extern unsigned char points_for_place;
extern unsigned char manufacturer_names;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char currency_choice;
extern unsigned char *manager_names;
extern char s_GPM__v2_00_XX_00719198[];
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int FUN_004ada40(HFILE file, int param_2, int param_3);
int strcpy();
int strncmp();

unsigned int FUN_004adb60(HFILE file)
{
    int the_total;
    char header_3[252];
    char *the_message1;
    short tail_2[2];
    char *the_message2;
    int limit_2;
    short this_loop[2];

    _lread(file, header_3, 0xe);
    the_total = 0xe;
    if (strncmp(header_3, s_GPM__v2_00_XX_00719198, 5) != 0) {
        LoadStringA(app_instance, 0x17b4, &title_buffer, 0xff);
        the_message1 = &title_buffer;
        LoadStringA(app_instance, 0x17b3, &text_buffer, 0xff);
        the_message2 = &text_buffer;
        show_message(main_window, the_message2, the_message1, 0);
        return 0;
    }
    else {
        strcpy(&DAT_0061b270, header_3);
        _lread(file, this_loop, 2);
        _lread(file, tail_2, 2);
        the_total = the_total + 4;
        _lread(file, &engine_capacity, 0x60);
        the_total = the_total + 0x60;
        _lread(file, &currency_choice, 0xc);
        the_total = the_total + 0xc;
        _lread(file, &points_for_place, 0x2c);
        the_total = the_total + 0x2c;
        _lread(file, &team_names, 0x118);
        the_total = the_total + 0x118;
        _lread(file, &driver_names, 0x67b);
        the_total = the_total + 0x67b;
        _lread(file, &designer_names, 0x294);
        the_total = the_total + 0x294;
        _lread(file, &engineer_names, 0x294);
        the_total = the_total + 0x294;
        _lread(file, &mechanic_names, 0x294);
        the_total = the_total + 0x294;
        _lread(file, &commercial_manager_names, 0x294);
        the_total = the_total + 0x294;
        _lread(file, &engine_names, 0x140);
        the_total = the_total + 0x140;
        _lread(file, &manufacturer_names, 0x140);
        the_total = the_total + 0x140;
        FUN_004ada40(file, &manager_names, 0x10);
        for (this_loop[0] = 0; this_loop[0] < 0xe; this_loop[0]++) {
            _lread(file, &teams[this_loop[0]], 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].manager, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].engine, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].logo, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].livery, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].field_004, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].home_circuit, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].home_country, 1);
            the_total = the_total + 1;
            _lread(file, &teams[this_loop[0]].control, 1);
            the_total = the_total + 1;
            _lread(file, teams[this_loop[0]].car_number, 3);
            the_total = the_total + 3;
        }
        for (this_loop[0] = 0; this_loop[0] < 0x4e; this_loop[0]++) {
            _lread(file, &drivers[this_loop[0]].character, 0xc);
            the_total = the_total + 0xc;
            _lread(file, &drivers[this_loop[0]], 1);
            the_total = the_total + 1;
            _lread(file, &drivers[this_loop[0]].team, 1);
            the_total = the_total + 1;
            _lread(file, &drivers[this_loop[0]].seat, 1);
            the_total = the_total + 1;
            _lread(file, &drivers[this_loop[0]].age, 1);
            the_total = the_total + 1;
            _lread(file, &drivers[this_loop[0]].pays_to_drive, 1);
            the_total = the_total + 1;
            _lread(file, &drivers[this_loop[0]].asking_price, 4);
            the_total = the_total + 4;
            _lread(file, &drivers[this_loop[0]].salary, 4);
            the_total = the_total + 4;
            _lread(file, &drivers[this_loop[0]].race_bonus, 4);
            the_total = the_total + 4;
            _lread(file, &drivers[this_loop[0]].championship_bonus, 4);
            the_total = the_total + 4;
            _lread(file, &drivers[this_loop[0]].races, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].wins, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].points, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].poles, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].fastest_laps, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].points_finishes, 2);
            the_total = the_total + 2;
            _lread(file, &drivers[this_loop[0]].championships, 1);
            the_total = the_total + 1;
        }
        limit_2 = 0x10;
        if (tail_2[0] == 1) {
            limit_2 = 0x1e;
        }
        for (this_loop[0] = 0; this_loop[0] < limit_2; this_loop[0]++) {
            _lread(file, &engines[this_loop[0]].quality, 1);
            the_total = the_total + 1;
        }
        for (this_loop[0] = 0; this_loop[0] < 0x20; this_loop[0]++) {
            _lread(file, &designers[this_loop[0]].ability, 1);
            the_total = the_total + 1;
            _lread(file, &designers[this_loop[0]].team, 1);
            the_total = the_total + 1;
            _lread(file, &designers[this_loop[0]], 1);
            the_total = the_total + 1;
            _lread(file, &engineers[this_loop[0]].ability, 1);
            the_total = the_total + 1;
            _lread(file, &engineers[this_loop[0]].team, 1);
            the_total = the_total + 1;
            _lread(file, &engineers[this_loop[0]], 1);
            the_total = the_total + 1;
            _lread(file, &mechanics[this_loop[0]].ability, 1);
            the_total = the_total + 1;
            _lread(file, &mechanics[this_loop[0]].team, 1);
            the_total = the_total + 1;
            _lread(file, &mechanics[this_loop[0]], 1);
            the_total = the_total + 1;
            _lread(file, &commercial_managers[this_loop[0]].ability, 1);
            the_total = the_total + 1;
            _lread(file, &commercial_managers[this_loop[0]].team, 1);
            the_total = the_total + 1;
            _lread(file, &commercial_managers[this_loop[0]], 1);
            the_total = the_total + 1;
        }
    }
    return 1;
}
