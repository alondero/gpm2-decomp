// MATCH: exact
// Oracle function at virtual address 0x004a77e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"
#include "team.h"

typedef int code();

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;

extern int unused_0;
extern int unused_1;

extern unsigned int DAT_005498d8;
extern int DAT_0057b294;
extern unsigned int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char DAT_006610f8;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
extern unsigned int main_window;
extern unsigned int scratch_buffer;
extern int active_control;
extern unsigned char DAT_00718b88;
extern unsigned char DAT_0071c800;
extern unsigned int _DAT_0054cb58;
extern char s_general_edy_00718b7c[];
extern char s_scruit_edy_00718b70[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action();
int FUN_004076e0(int callback, int milliseconds);
int start_page_timer(int callback, int rate);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page_busy(int flags);
int disable_control(int control);
int fade_to_black(code *callback);
int draw_scrutineering_page(void);
int FUN_004a8000(void);
int scrutineering_page_action(void);
int play_commentary(int kind, unsigned int flags, int param_3, int param_4, int param_5, int param_6, int param_7);
int close_windows(void);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int wait_for_network(int timeout);
int FUN_0050ada0();
int set_window_title(int mode);

void show_scrutineering_page(void)
{
#pragma pack(push, 1)
    struct {
        int loop;
        int packet[7];
        int third;
        int second;
        int first;
        int tail[4];
    } f;
#pragma pack(pop)

    close_windows();
    set_window_title(0);
    page_choice_1 = 0;
    DAT_006610f8 = 0;
    load_file(s_scruit_edy_00718b70, scratch_buffer, 0x6270);
    GetSystemMenu(main_window, 1);
    control_pictures = page_button_pictures;
    load_file(s_general_edy_00718b7c, control_pictures, 0x14a0);
    fade_to_black((void *)no_key_action);
    open_page((void *)draw_scrutineering_page, (void *)scrutineering_page_action, (void *)no_key_action);
    add_control(2, &DAT_00718b88, 0x23a, 0x199, 2, 0x400d, 1, 7, 0);
    if (network_mode != 0) {
        disable_control(1);
        DAT_0057b294 = 0;
        DAT_005498d8 = 0;
        _DAT_0054cb58 = DAT_005498d8;
        DAT_0071c800 = 1;
    }
    show_page_busy(0);
    f.first = (int)race_finishers[0].car;
    f.second = (int)race_finishers[1].car;
    f.third = (int)race_finishers[2].car;
    if ((network_mode != 0) && (network_player == 0)) {
        f.packet[0] = 0x4e;
        f.packet[1] = 0;
        f.packet[2] = 2;
        f.packet[3] = 0;
        f.packet[4] = 0;
        f.packet[5] = 0;
        f.packet[6] = 0;
        for (f.loop = 0; f.loop < (network_players + 0); f.loop = f.loop + 1) {
            if (cars[f.first].team == f.loop) {
                f.packet[2] = 2;
            }
            else if ((cars[f.second].team == f.loop) ||
                (cars[f.third].team == f.loop)) {
                f.packet[2] = 3;
            }
            else {
                f.packet[2] = 5;
            }
        }
        send_packet(0x52, 0, f.loop, 0, f.packet, 0x1c);
    }
    else {
        if (teams[cars[f.first].team].control == 1) {
            play_commentary(0x4e, 0, 2, 0, 0, 0, 0);
        }
        else if ((teams[cars[f.second].team].control == 1)
            || (teams[cars[f.third].team].control ==
            1)) {
            play_commentary(0x4e, 0, 3, 0, 0, 0, 0);
        }
        else {
            play_commentary(0x4e, 1, 5, 0, 0, 0, 0);
        }
    }
    wait_for_network(2000);
    if ((network_mode != 0) && (network_player == 0)) {
        wait_for_network(5000);
    }
    start_page_timer((void *)FUN_004a8000, 5);
    if (network_mode != 0) {
        if (network_player == 0) {
            f.tail[0] = 3;
            f.tail[1] = (int)race_finishers[0].car;
            f.tail[2] = (int)race_finishers[1].car;
            f.tail[3] = (int)race_finishers[2].car;
            send_packet(0x1d, 0, 0xfe, 0, f.tail, 0x10);
            FUN_0050ada0();
            active_control = 1;
            FUN_004076e0((void *)scrutineering_page_action, 5000);
        }
        goto timer_done;
    }
    FUN_004076e0((void *)scrutineering_page_action, 10000);
timer_done:
    ;
}
