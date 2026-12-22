// MATCH: exact
// Oracle function at virtual address 0x004a3e80.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char DAT_00589fa2;
extern unsigned char DAT_00645dd7;
extern unsigned char DAT_0064604f;
extern unsigned char car_incident;
extern unsigned char DAT_0066d1b4;
extern unsigned short car_count;
extern unsigned short race_flags;
extern unsigned int page_choice_1;
extern short race_index;
extern unsigned char stages_to_play;
extern unsigned int common_button_pictures;
extern unsigned char text_buffer;
extern unsigned int control_pictures;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char DAT_0071505c;
extern unsigned int control_count;
extern unsigned char DAT_00718a9c;
extern unsigned char DAT_00718aa0;
extern unsigned char DAT_00718aa4;
extern char s_Backup_Gps_00718aa8[];
extern char s_Grand_Prix_Manager_2_00715030[];
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int stop_go_to_race_timer(void);
int race_announcement_page_key(void);
int draw_race_announcement_page(void);
int race_announcement_page_action(void);
int allocate_race(void);
int save_or_load(int mode, char *name);
int play_music(int tune);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int start_link_poll_timer(int fast);
int memset();

void show_race_announcement_page(void)
{
    int the_loop;
    int the_row_y;
    char *the_backup_text;

    the_loop = 0;
    if ((network_mode != 0) && (page_choice_1 == 0)) {
        race_flags = 0;
        memset(&DAT_0066d1b4, 0, 4);
        allocate_race();
        stop_go_to_race_timer();
        start_link_poll_timer(1);
    }
    DAT_00645dd7 = 0;
    memset(&car_incident, 0, 0x27);
    car_count = 0;
    control_pictures = common_button_pictures;
    if (page_choice_1 == 0) {
        if ((race_index & 1) != 0) {
            play_music(5, 0);
        }
        else {
            play_music(6, 0);
        }
    }
    DAT_00589fa2 = 1;
    if (DAT_0071505c != 0) {
        open_page(draw_race_announcement_page, race_announcement_page_action, race_announcement_page_key);
    }
    else {
        open_page(draw_race_announcement_page, race_announcement_page_action, no_key_action);
    }
    if (((network_mode != 0) && (network_player != 0)) && (page_choice_1 == 0)) {
        show_page(0);
        send_packet(0x7f, 0, 0xfc, 0, &page_choice_1, 1);
    }
    else {
        add_control(0, &DAT_00718a9c, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        if (page_choice_1 == 0) {
            add_control(0, &DAT_00718aa0, 500, 0x199, 2, 0x401b, 1, 9, 0);
            if (network_mode != 0) {
                disable_control(control_count - 1);
                disable_control(control_count - 2);
            }
            for (the_loop = 0; the_loop < 5; the_loop = the_loop + 1) {
                if (3 <= the_loop) {
                    the_row_y = (the_loop - 3) * 0x30 + 0xdc;
                }
                else {
                    the_row_y = the_loop * 0x30 + 0xdc;
                }
                add_control(0, &DAT_00718aa4, ((the_loop < 3) - 1 & 0xb8) + 0x88, the_row_y, 0x3c,
                    0, 0, ((((unsigned int)(((int)(unsigned int)stages_to_play >> (char)the_loop) & 1U) < 1) ? -1 : 0) & 0xfffffffe) + 3, 0);
            }
        }
        show_page(0);
        if (((network_mode != 0) && (network_player == 0)) && (page_choice_1 == 0)) {
            save_or_load(1, s_Backup_Gps_00718aa8);
            LoadStringA(app_instance, 0x3b4d, &text_buffer, 0xff);
            the_backup_text = &text_buffer;
            send_plain_race_text(0xfe, main_window, the_backup_text, s_Grand_Prix_Manager_2_00715030, 0);
            for (the_loop = 0; the_loop < 8; the_loop = the_loop + 1) {
                (&DAT_0064604f)[the_loop] = 0;
            }
        }
    }
}
