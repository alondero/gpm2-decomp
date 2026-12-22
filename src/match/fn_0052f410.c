// MATCH: exact
// Oracle function at virtual address 0x0052f410.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"

extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;
extern short grid_slots;
extern short race_team;
extern short focus_car;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern char text_buffer;
extern char title_buffer;
extern int main_window;
extern int app_instance;
unsigned char * driver_name(int driver);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message_over_race(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int trim_name(int name, int trimmed);
int update_race_panel(unsigned int mask, unsigned int now);
int set_pit_lap_fields(int car);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int restore_area(int x, int y, int width, int height);
int refresh_windows(void);
int store_window(int window, unsigned int handle);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
unsigned int car_passes_check(int car, UINT string_id);
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void send_watched_car_out(void)
{
    struct {
        int title;
        int title_2;
        int format;
        int text_2;
        int text_3;
        int cccc;
        int sprite;
        char name[52];
        char message[52];
        char text[200];
        unsigned char first;
        unsigned char second;
    } frame;

    if ((network_mode != 0) && (network_player != 0)) {
        frame.first = (unsigned char)race_seat;
        frame.second = (unsigned char)race_team;
        send_packet(0x39, 0, 0xfc, 0, &frame.first, 2);  }
    else {
        if (session_type != 5) {
            if ((session_type == 2) && (car_passes_check((int)focus_car, 0x3b6e) == 0)) {
                return;
            }
            if ((cars[focus_car].state == 0x87) ||
                ((cars[focus_car].state == 0x82 ||
                (cars[focus_car].lap_limit <=
                *(unsigned char *)(focus_car * 0x606 + 0x22 - 1 + DAT_00638ba8))))) {
                if ((session_type == 1) || ((race_flags & 8) != 0)) {
                    LoadStringA(app_instance, 0x240f, &text_buffer, 0xff);
                    frame.cccc = (int)&text_buffer;
                    strcpy(frame.message, frame.cccc);
                }
                else if (session_type == 2) {
                    LoadStringA(app_instance, 0x240e, &text_buffer, 0xff);
                    frame.text_3 = (int)&text_buffer;
                    strcpy(frame.message, frame.text_3);
                }
                else {
                    LoadStringA(app_instance, 0x2410, &text_buffer, 0xff);
                    frame.text_2 = (int)&text_buffer;
                    strcpy(frame.message, frame.text_2);
                }
                trim_name((int)driver_name((int)cars[focus_car].driver), (int)frame.name);
                LoadStringA(app_instance, 0x1bf5, &text_buffer, 0xff);
                frame.format = (int)&text_buffer;
                sprintf(frame.text, frame.format, frame.name, frame.message);
                if ((network_mode != 0) && (network_player == 0) &&
                    (cars[focus_car].team != network_player)) {
                    LoadStringA(app_instance, 0x1bf6, &title_buffer, 0xff);
                    frame.title_2 = (int)&title_buffer;
                    send_plain_race_text((int)cars[focus_car].team, main_window,
                        frame.text, frame.title_2, 0);
                }
                else {
                    LoadStringA(app_instance, 0x1bf6, &title_buffer, 0xff);
                    frame.title = (int)&title_buffer;
                    show_message_over_race(main_window, frame.text, frame.title, 0);
                }
            }
            else if ((cars[focus_car].state == 0x8d) &&
                (cars[focus_car].status < 8)) {
                frame.sprite = 0x82;
                restore_area((int)cars[focus_car].x,
                    (int)cars[focus_car].y, 0xc, 0xc);
                if ((cars[focus_car].lap == 0) &&
                    (cars[focus_car].status < 8)) {
                    cars[focus_car].track_position = (&grid_slots)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].x = (&grid_slots)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].y = (&grid_slots)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].heading = (&grid_slots)[frame.sprite] * 2;
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].lane_target = (&grid_slots)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    cars[focus_car].lane_offset =
                        cars[focus_car].lane_target;
                    cars[focus_car].stop_counter = 0;
                    cars[focus_car].stop_time = 0;
                    show_area((int)cars[focus_car].x,
                        (int)cars[focus_car].y, 0xc, 0xc);
                }
                cars[focus_car].laps_since_pit = 0;
                race_flags = race_flags & 0xff7f;
                refresh_windows();
                send_car_out((int)race_seat, (int)race_team);
                if ((network_mode != 0) && (network_player == 0)) {
                    send_race_action(0, 0, 0x74, (int)focus_car, 0);
                }
                set_pit_lap_fields((int)focus_car);
                update_race_panel(0x80, 1);
                store_window(0, main_window);
                start_race_clock();
            }
        }
    }
}
