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
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int FUN_004a3e30(void);
int FUN_004a41b0(void);
int draw_race_announcement_page(void);
int race_announcement_page_action(void);
int FUN_004a7780(void);
int save_or_load(int param_1, char *param_2);
int play_music(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00538980(int param_1);
int memset();

void show_race_announcement_page(void)
{
    struct {
        char *backup_text;
        int row_y;
        int loop;
    } frame;

    frame.loop = 0;
    if ((network_mode != 0) && (page_choice_1 == 0)) {
        race_flags = 0;
        memset(&DAT_0066d1b4, 0, 4);
        FUN_004a7780();
        FUN_004a3e30();
        FUN_00538980(1);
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
        open_page(draw_race_announcement_page, race_announcement_page_action, FUN_004a41b0);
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
            for (frame.loop = 0; frame.loop < 5; frame.loop = frame.loop + 1) {
                if (3 <= frame.loop) {
                    frame.row_y = (frame.loop - 3) * 0x30 + 0xdc;
                }
                else {
                    frame.row_y = frame.loop * 0x30 + 0xdc;
                }
                add_control(0, &DAT_00718aa4, ((frame.loop < 3) - 1 & 0xb8) + 0x88, frame.row_y, 0x3c,
                    0, 0, ((((unsigned int)(((int)(unsigned int)stages_to_play >> (char)frame.loop) & 1U) < 1) ? -1 : 0) & 0xfffffffe) + 3, 0);
            }
        }
        show_page(0);
        if (((network_mode != 0) && (network_player == 0)) && (page_choice_1 == 0)) {
            save_or_load(1, s_Backup_Gps_00718aa8);
            LoadStringA(app_instance, 0x3b4d, &text_buffer, 0xff);
            frame.backup_text = &text_buffer;
            FUN_00531b40(0xfe, main_window, frame.backup_text, s_Grand_Prix_Manager_2_00715030, 0);
            for (frame.loop = 0; frame.loop < 8; frame.loop = frame.loop + 1) {
                (&DAT_0064604f)[frame.loop] = 0;
            }
        }
    }
}
