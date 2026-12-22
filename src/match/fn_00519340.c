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
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int no_key_action(void);
int start_page_timer(unsigned int param_1, unsigned int param_2);
int load_backdrop(char *param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int draw_live_results_page(void);
int live_results_page_action(void);
int FUN_0051bd80(void);
int FUN_0051c0e0(void);
int FUN_00522300(int param_1);
int FUN_00523130(void);
int FUN_00531520(int param_1);
unsigned int wait_for_messages(unsigned int param_1);

void show_live_results_page(int param_1)
{
    unsigned int local_8;

    if (network_mode != 0) {
        FUN_00523130();
    }
    if (((network_mode != 0) && (network_player == 0)) && (param_1 == 0xc)) {
        FUN_00522300(0);
        FUN_00531520(1);
        wait_for_messages(0x4b0);
        local_8 = 1;
        send_packet(0x1d, 0, 0xfe, 0, &local_8, 4);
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
        start_page_timer((void *)FUN_0051bd80, 1);
        FUN_0051bd80();
    }
    else {
        start_page_timer((void *)FUN_0051c0e0, 0xf);
    }
}
