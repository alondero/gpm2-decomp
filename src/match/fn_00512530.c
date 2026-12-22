// MATCH: exact
// Oracle function at virtual address 0x00512530.

#include <windows.h>

extern short DAT_0066d40a;
extern unsigned char text_colour;
extern int app_instance;
extern short focus_car;
extern char text_buffer[];
extern char DAT_00646080[];
extern int network_mode;
extern int network_player;
extern unsigned short DAT_0066e508;
int sprintf();
int strlen();
int FUN_00527180();
void send_packet();
void FUN_00512650();

void FUN_00512530(int param_1, int param_2)
{
    struct {
        char *text;
        char buf[200];
    } f;

    if (DAT_0066d40a == 0) {
        return;
    }
    text_colour = 0xb;
    if (param_1 == 1) {
        LoadStringA(app_instance, param_2, text_buffer, 0xff);
        f.text = text_buffer;
        sprintf(f.buf, "%d: %s", FUN_00527180(focus_car), f.text);
    } else {
        strcpy(f.buf, &DAT_00646080[param_2 * 151]);
        if (network_mode != 0 && network_player == 0 && (DAT_0066e508 & 8) == 0) {
            send_packet(0x36, 2, 0xfd, 0, f.buf, strlen(f.buf) + 1);
        }
    }
    FUN_00512650(f.buf);
}
