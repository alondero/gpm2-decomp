// MATCH: exact
// Oracle function at virtual address 0x005272f0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memcpy
#undef strcpy
#undef strlen
#include "network_state.h"
#include "popup.h"
#include "window.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char car_out_text;
extern int car_out_shown;
extern short race_view_on;
extern int page_draw;
int restore_window(int window);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int draw_pit_stops_page(void);
int show_car_out_panel(void);
unsigned int cars_out_waiting(void);
int memcpy();
int strcpy();
int strlen();

void share_waiting_cars(void)
{
    struct frame {
        int count;
        int i;
        unsigned char data;
        char records [523];
        size_t size;
        char *place;
        int team;
        int cars_waiting;
    } f;

    f.cars_waiting = cars_out_waiting();
    if (((f.cars_waiting == 0) || (race_view_on == 0))) goto function_end;
    if ((((int)page_draw == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page))) goto function_end;
    {
        if ((network.mode != 0) && (network.player == 0)) {
            for (f.team = 1; f.team < network.players; f.team = f.team + 1) {
                f.i = 0;
                f.size = 0xc;
                f.place = f.records;
                f.count = 0;
                f.data = (unsigned char)f.cars_waiting;
                for (f.i = 0; f.i < (int)(unsigned int)f.data; f.i = f.i + 1) {
                    if (cars[cars_out[f.i].car].team ==
                        f.team) {
                        memcpy(f.place, &cars_out[f.i], f.size);
                        f.place = f.place + f.size;
                        f.count = f.count + 1;
                    }
                }
                strcpy(f.place, &car_out_text);
                f.place = f.place + strlen(&car_out_text) + 1;
                if (f.count != 0) {
                    send_packet(0x3c, 0, 0xfd, 0, &f.data, (int)f.place - (int)&f.data);
                }
            }
        }
        restore_window(0);
        car_out_shown = 0;
        show_car_out_panel();
    }
function_end:
    ;
}
