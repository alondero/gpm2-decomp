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
extern unsigned char DAT_0069ced0;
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
extern unsigned char DAT_00716250;
extern unsigned char *manager_names;
extern char s_GPM__v2_00_XX_00719198[];
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004ada40(HFILE param_1, int param_2, int param_3);
int strcpy();
int strncmp();

unsigned int FUN_004adb60(HFILE param_1)
{
    struct {
        char *message2;
        char *message1;
        int limit;
        short loop[2];
        int total;
        char header[252];
        short tail[2];
    } frame;

    _lread(param_1, frame.header, 0xe);
    frame.total = 0xe;
    if (strncmp(frame.header, s_GPM__v2_00_XX_00719198, 5) != 0) {
        LoadStringA(app_instance, 0x17b4, &title_buffer, 0xff);
        frame.message1 = &title_buffer;
        LoadStringA(app_instance, 0x17b3, &text_buffer, 0xff);
        frame.message2 = &text_buffer;
        show_message(main_window, frame.message2, frame.message1, 0);
        return 0;
    }
    else {
        strcpy(&DAT_0061b270, frame.header);
        _lread(param_1, frame.loop, 2);
        _lread(param_1, frame.tail, 2);
        frame.total = frame.total + 4;
        _lread(param_1, &DAT_0069ced0, 0x60);
        frame.total = frame.total + 0x60;
        _lread(param_1, &DAT_00716250, 0xc);
        frame.total = frame.total + 0xc;
        _lread(param_1, &points_for_place, 0x2c);
        frame.total = frame.total + 0x2c;
        _lread(param_1, &team_names, 0x118);
        frame.total = frame.total + 0x118;
        _lread(param_1, &driver_names, 0x67b);
        frame.total = frame.total + 0x67b;
        _lread(param_1, &designer_names, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &engineer_names, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &mechanic_names, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &commercial_manager_names, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &engine_names, 0x140);
        frame.total = frame.total + 0x140;
        _lread(param_1, &manufacturer_names, 0x140);
        frame.total = frame.total + 0x140;
        FUN_004ada40(param_1, &manager_names, 0x10);
        for (frame.loop[0] = 0; frame.loop[0] < 0xe; frame.loop[0]++) {
            _lread(param_1, &teams[frame.loop[0]], 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].manager, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].engine, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].logo, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].livery, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].field_004, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].home_circuit, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].home_country, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &teams[frame.loop[0]].control, 1);
            frame.total = frame.total + 1;
            _lread(param_1, teams[frame.loop[0]].car_number, 3);
            frame.total = frame.total + 3;
        }
        for (frame.loop[0] = 0; frame.loop[0] < 0x4e; frame.loop[0]++) {
            _lread(param_1, &drivers[frame.loop[0]].character, 0xc);
            frame.total = frame.total + 0xc;
            _lread(param_1, &drivers[frame.loop[0]], 1);
            frame.total = frame.total + 1;
            _lread(param_1, &drivers[frame.loop[0]].team, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &drivers[frame.loop[0]].seat, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &drivers[frame.loop[0]].age, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &drivers[frame.loop[0]].pays_to_drive, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &drivers[frame.loop[0]].asking_price, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &drivers[frame.loop[0]].salary, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &drivers[frame.loop[0]].race_bonus, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &drivers[frame.loop[0]].championship_bonus, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &drivers[frame.loop[0]].races, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].wins, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].points, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].poles, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].fastest_laps, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].points_finishes, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &drivers[frame.loop[0]].championships, 1);
            frame.total = frame.total + 1;
        }
        frame.limit = 0x10;
        if (frame.tail[0] == 1) {
            frame.limit = 0x1e;
        }
        for (frame.loop[0] = 0; frame.loop[0] < frame.limit; frame.loop[0]++) {
            _lread(param_1, &engines[frame.loop[0]].quality, 1);
            frame.total = frame.total + 1;
        }
        for (frame.loop[0] = 0; frame.loop[0] < 0x20; frame.loop[0]++) {
            _lread(param_1, &designers[frame.loop[0]].ability, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &designers[frame.loop[0]].team, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &designers[frame.loop[0]], 1);
            frame.total = frame.total + 1;
            _lread(param_1, &engineers[frame.loop[0]].ability, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &engineers[frame.loop[0]].team, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &engineers[frame.loop[0]], 1);
            frame.total = frame.total + 1;
            _lread(param_1, &mechanics[frame.loop[0]].ability, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &mechanics[frame.loop[0]].team, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &mechanics[frame.loop[0]], 1);
            frame.total = frame.total + 1;
            _lread(param_1, &commercial_managers[frame.loop[0]].ability, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &commercial_managers[frame.loop[0]].team, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &commercial_managers[frame.loop[0]], 1);
            frame.total = frame.total + 1;
        }
    }
    return 1;
}
