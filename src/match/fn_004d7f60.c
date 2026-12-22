// MATCH: exact
// Oracle function at virtual address 0x004d7f60.

extern char mail_count;
extern unsigned int page_choice_2;
extern int page_choice_3;
extern short player_team;
extern int control_count;
extern char DAT_0071a878;
extern char DAT_0071a87c;
extern char DAT_0071a880;
extern char DAT_0071a884;
extern char DAT_0071a888;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int disable_control(int control);
int next_event(void);
int draw_mail_message_page(void);
int FUN_004d8130(int team, int param_2, unsigned int control);
int new_mail_page_action(void);

void show_new_mail_page(void)
{
    if (*(short *)(&mail_count + player_team * 2) >= 1) {
        page_choice_2 = (int)*(short *)(&mail_count + player_team * 2) | page_choice_3 << 8;
        open_page(draw_mail_message_page, new_mail_page_action, no_key_action);
        add_control(1, &DAT_0071a878, 500, 0x199, 0, 0x4027, 0, 5, 0);
        add_control(2, &DAT_0071a87c, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
        if (*(short *)(&mail_count + player_team * 2) < 2) {
            disable_control(control_count - 1);
            disable_control(control_count - 2);
        }
        else {
            if (page_choice_3 <= 0) {
                dim_control(2, 0);
            }
            if (*(short *)(&mail_count + player_team * 2) - 1 <= page_choice_3) {
                dim_control(1, 0);
            }
        }
        add_control(3, &DAT_0071a880, 0x23a, 0x135, 0, 0x20, 0, 0xf, 0);
        FUN_004d8130((int)player_team, page_choice_3, control_count - 1);
        add_control(1, &DAT_0071a884, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
        add_control(2, &DAT_0071a888, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        show_page(0);
    }
    else {
        next_event();
    }
}
