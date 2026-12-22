// MATCH: exact
// Oracle function at virtual address 0x0050b100.

#include "car.h"

extern char no_key_action[];
extern char draw_start_lights_page[];
extern char DAT_0050b920[];
extern char start_lights_page_action[];
extern int network_player;
extern int network_mode;
extern short DAT_0061b262;
extern short DAT_0061b26e;
extern int DAT_00651474;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern short DAT_00651b48;
extern int DAT_006610fc;
extern char DAT_0066d268;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short DAT_0067db28;
extern unsigned char stages_to_play;
extern int control_pictures;
extern int page_button_pictures;
extern int main_window;
extern int graphics_buffer;
extern int control_count;
extern char DAT_0071bea4[];
extern char DAT_0071bebc[];
struct block_12 { char bytes[12]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int load_file();
extern int start_page_timer();
extern int open_page();
extern int add_control();
extern int show_page();
extern int disable_control();
extern int FUN_00486220();
extern int FUN_00487020();
extern int play_music();
extern int store_window();
extern int send_packet();
extern int FUN_0050add0();
extern int set_session_started();
extern int FUN_0050b0c0();
extern int FUN_0050bf20();
extern int FUN_0050c410();
extern int FUN_00523130();

void show_start_lights_page(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char local_24;
        char pad_1[3];
        int local_20;
        int local_1c;
        char local_18[12];
        char local_c[8];
        int local_4;
    } _f;
#pragma pack(pop)

    race_view_on = 1;
    DAT_00651474 = 0;
    DAT_00651596 = DAT_0067db28;
    DAT_00651b0c = DAT_00651596;
    FUN_00486220();
    for (_f.local_4 = 0; _f.local_4 < 0x27; _f.local_4++) {
        if (cars[_f.local_4].status < 8) {
            cars[_f.local_4].status = (char)session_type;
        }
    }
    if ((stages_to_play >> session_type - 1 & 1) != 0) {
        *(struct block_12 *)_f.local_18 = *(struct block_12 *)DAT_0071bea4;
        memset(_f.local_c, 0, 8);
        load_file((int)_f.local_18, graphics_buffer, 0x2e40);
        load_file("stlites.edy", graphics_buffer + 0x4e20, 0x1a40);
        if (session_type == 5) {
            play_music(0x2f, 0);
        }
        if (network_mode != 0 && network_player == 0 && (race_flags & 8) == 0) {
            _f.local_20 = 4;
            _f.local_1c = session_type;
            send_packet(0x1d, 0, 0xfe, 0, (int)&_f.local_20, 8);
        }
        control_pictures = page_button_pictures;
        DAT_0061b26e = 0;
        DAT_0061b262 = 1;
        if (network_mode != 0 && network_mode == 2) {
            FUN_00523130();
        }
        open_page((int)draw_start_lights_page, (int)start_lights_page_action, (int)no_key_action);
        add_control(0, (int)DAT_0071bebc, 0x23a, 0x199, 0, 0x400d, 0, 7, 0);
        if (network_mode != 0 && network_player != 0) {
            disable_control(control_count - 1);
        }
        show_page(0);
        store_window(0, main_window);
        if (session_type == 5) {
            DAT_006610fc = 0;
            start_page_timer((int)DAT_0050b920, 2);
        }
    }
    else {
        FUN_0050c410();
        if (session_type == 2) {
        }
        else {
            if (DAT_00651b48 != 0 && session_type >= 2) {
                DAT_00651b48 = 0;
                session_type--;
            }
            set_session_started(0);
            _f.local_24 = (char)session_type;
            session_type++;
            if (_f.local_24 >= 5) {
                FUN_0050bf20();
            }
            else {
                if (session_type == 4) {
                    FUN_00487020();
                    if (((unsigned int)stages_to_play >> 4 & 1) != 0 || ((unsigned int)stages_to_play >> 3 & 1) != 0) {
                        FUN_0050b0c0();
                        DAT_0066d268 = 1;
                    }
                    else {
                        FUN_0050add0(0);
                    }
                }
                else {
                    FUN_0050add0(0);
                }
            }
        }
    }
}
