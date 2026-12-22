// MATCH: exact
// Oracle function at virtual address 0x0051eff0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "result.h"
#include "car.h"
#include "driver.h"

extern unsigned int car_is_stalled_on_grid;
extern unsigned int stalled_grid_car;
extern unsigned int network_mode;
extern short grid_slots;
extern unsigned char car_has_stalled;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int restore_area(int x, int y, int width, int height);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int put_car_in_pit(int car, int team);
int report_incident(unsigned int incident, int car, int other_car);
int show_network_message(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int send_race_text(unsigned char kind, unsigned int target, unsigned int unused_window, char *first, char *second, unsigned char extra);
int rand();
int sprintf();

void stall_cars(void)
{
    int counter_9;
    int this_format;
    int format;
    char text_9[100];
    int flag_2;
    int loop_4;
    int text_2;
    int the_text;
    int the_random;

    flag_2 = 0;
    for (loop_4 = 0; loop_4 < 0x27; loop_4 = loop_4 + 1) {
        if (cars[loop_4].status >= 8) continue;
        if (cars[loop_4].state == 0x87) continue;
        if (cars[loop_4].state == 0x82) continue;
        if (cars[loop_4].state == 0x8d) continue;
        if (cars[loop_4].state == 0x85) continue;
        if (cars[loop_4].state == 0x13) continue;
        if (cars[loop_4].state == 0x8e) continue;
        the_random = ((int)(char)drivers[cars[loop_4].driver].experience * 0x23 + 0x1a) * rand() / 0x7fff;
        if ((the_random == 0) && (!flag_2)) {
            if (session_type == 5) {
                cars[loop_4].state = 0x8f;
                LoadStringA(app_instance, 0x2345, &text_buffer, 0xff);
                format = (int)&text_buffer;
                sprintf(text_9, format, driver_name((int)cars[loop_4].driver));
                race_times[loop_4].driver =
                    cars[loop_4].driver;
                race_times[loop_4].team =
                    cars[loop_4].team;
                race_times[loop_4].laps =
                    (unsigned short)cars[loop_4].lap;
                play_commentary(0x40, 0, 1, (int)(char)drivers[cars[loop_4].driver].id
                    , 0, 0, 0);
            }
            else if (session_type == 4) {
                car_is_stalled_on_grid = 1;
                stalled_grid_car = loop_4;
                (&car_has_stalled)[loop_4] = 1;
                cars[loop_4].state = 0x13;
                counter_9 = 0x82;
                cars[loop_4].track_position = (&grid_slots)[counter_9];
                counter_9 = counter_9 + 1;
                restore_area((int)cars[loop_4].x,
                    (int)cars[loop_4].y, 8, 8);
                put_car_in_pit(loop_4, 10);
                LoadStringA(app_instance, 0x2346, &text_buffer, 0xff);
                this_format = (int)&text_buffer;
                sprintf(text_9, this_format, driver_name((int)cars[loop_4].driver));
            }
            report_incident(0xc, loop_4, 0xffffffff);
            if (network_mode != 0) {
                LoadStringA(app_instance, 0x2347, &text_buffer, 0xff);
                the_text = (int)&text_buffer;
                send_race_text(1, 0xfb, main_window, text_9, the_text, 0);
            }
            else if (race_view_on != 0) {
                LoadStringA(app_instance, 0x2347, &text_buffer, 0xff);
                text_2 = (int)&text_buffer;
                show_network_message(main_window, text_9, text_2, 0);
            }
            flag_2 = 1;
        }
    }
}
