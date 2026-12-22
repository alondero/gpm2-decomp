// MATCH: exact
// Oracle function at virtual address 0x00512530.

#include <windows.h>

extern short race_view_on;
extern unsigned char text_colour;
extern int app_instance;
extern short focus_car;
extern char text_buffer[];
extern char race_message_texts[];
extern int network_mode;
extern int network_player;
extern unsigned short race_flags;
int sprintf();
int strlen();
int car_number();
void send_packet();
void draw_race_message();

void show_race_message(int kind, int string_id)
{
    char buf_2[200];
    char *the_text;

    if (race_view_on == 0) {
        return;
    }
    text_colour = 0xb;
    if (kind == 1) {
        LoadStringA(app_instance, string_id, text_buffer, 0xff);
        the_text = text_buffer;
        sprintf(buf_2, "%d: %s", car_number(focus_car), the_text);
    } else {
        strcpy(buf_2, &race_message_texts[string_id * 151]);
        if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
            send_packet(0x36, 2, 0xfd, 0, buf_2, strlen(buf_2) + 1);
        }
    }
    draw_race_message(buf_2);
}
