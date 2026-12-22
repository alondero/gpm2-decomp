// MATCH: exact
// Oracle function at virtual address 0x0052aa70.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int network_player;
extern int network_mode;
extern int race_list_owner;
extern int control_count;
int no_key_action();
int lap_times_page_action();
int draw_lap_times_page();
void open_page();
void add_control();
void disable_control();
void show_page();

void show_lap_times_page(int value)
{
    open_page((int)draw_lap_times_page, (int)lap_times_page_action, (int)no_key_action);
    add_control(value, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    add_control(2, "", 0x23a, 0x167, 2, 0x6c, 1, 0x13, 0);
    add_control(2, "", 0x1f4, 0x199, 2, 0x4027, 1, 0xf, 0);
    add_control(2, "", 0x1ae, 0x199, 2, 0x4025, 1, 0xd, 0);
    if (network_mode != 0 && race_list_owner != 0xc8 && race_list_owner != network_player) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
        disable_control(control_count - 3);
        disable_control(control_count - 4);
    }
    show_page(0);
}
