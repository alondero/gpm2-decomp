// MATCH: exact
// Oracle function at virtual address 0x00512530.

#include <windows.h>

extern short race_view_on;
extern unsigned char text_colour;
extern int app_instance;
extern short focus_car;
extern char text_buffer[];
extern char DAT_00646080[];
extern int network_mode;
extern int network_player;
extern unsigned short race_flags;
int sprintf();
int strlen();
int car_number();
void send_packet();
void FUN_00512650();

void FUN_00512530(int param_1, int string_id)
{
    struct {
        char *text;
        char buf[200];
    } f;

    if (race_view_on == 0) {
        return;
    }
    text_colour = 0xb;
    if (param_1 == 1) {
        LoadStringA(app_instance, string_id, text_buffer, 0xff);
        f.text = text_buffer;
        sprintf(f.buf, "%d: %s", car_number(focus_car), f.text);
    } else {
        strcpy(f.buf, &DAT_00646080[string_id * 151]);
        if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
            send_packet(0x36, 2, 0xfd, 0, f.buf, strlen(f.buf) + 1);
        }
    }
    FUN_00512650(f.buf);
}
