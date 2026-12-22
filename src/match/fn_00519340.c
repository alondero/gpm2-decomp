// MATCH: exact
// Oracle function at virtual address 0x00519340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0054dfbc;
extern int network_player;
extern int network_mode;
extern int race_list_owner;
extern char roll_row;
extern int roll_y;
extern char session_started;
extern int graphics_buffer;
extern int scratch_buffer;
extern int control_count;
extern char DAT_0071be7c;
extern char DAT_0071c1a4;
extern char s_dumgame_pcx_0071c198[];
extern char s_redbloks_edy_0071c188[];
extern char s_resulcar_edy_0071c178[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action(void);
int start_page_timer(unsigned int callback, unsigned int rate);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int draw_live_results_page(void);
int live_results_page_action(void);
int scroll_race_results(void);
int scroll_qualifying_times(void);
int set_start_fuel(int restored);
int remove_system_menu(void);
int send_team_cars(int team);
unsigned int wait_for_messages(unsigned int timeout);

void show_live_results_page(int param_1)
{
    unsigned int data;

    if (network_mode != 0) {
        remove_system_menu();
    }
    if (((network_mode != 0) && (network_player == 0)) && (param_1 == 0xc)) {
        set_start_fuel(0);
        send_team_cars(1);
        wait_for_messages(0x4b0);
        data = 1;
        send_packet(0x1d, 0, 0xfe, 0, &data, 4);
    }
    DAT_0054dfbc = param_1;
    roll_row = 0;
    roll_y = 0x15e;
    load_file(s_resulcar_edy_0071c178, graphics_buffer, 62000);
    load_file(s_redbloks_edy_0071c188, scratch_buffer, 0x6e9a);
    load_backdrop(s_dumgame_pcx_0071c198, 0x104);
    open_page((void *)draw_live_results_page, (void *)live_results_page_action, (void *)no_key_action);
    add_control(2, &DAT_0071c1a4, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (((network_mode != 0) && (network_player != 0)) && ((session_started == 0 && (param_1 == 0xc))))
    {
        disable_control(control_count - 1);
    }
    if (((network_mode != 0) && (param_1 == 2)) &&
        ((race_list_owner != 200 && ((&network_player)[0] != race_list_owner)))) {
        disable_control(control_count - 1);
    }
    show_page(0);
    if (network_mode != 0) {
        (*(unsigned char *)((char *)&DAT_0071be7c + 0)) = 2;
        start_page_timer((void *)scroll_race_results, 1);
        scroll_race_results();
    }
    else {
        start_page_timer((void *)scroll_qualifying_times, 0xf);
    }
}
