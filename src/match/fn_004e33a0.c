// MATCH: exact
// Oracle function at virtual address 0x004e33a0.

extern unsigned int page_choice_2;
extern unsigned int active_control;
extern unsigned char DAT_0071aa98;
extern unsigned char DAT_0071aa9c;
int advance_game(char key);
int show_page(unsigned int flags);
int set_up_control(int control, char *label, unsigned int key, int key_position, int picture, unsigned int flags);
int show_achievement_page(void);

void achievement_graph_page_action(void)
{
    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        show_achievement_page();
        break;
    case 2:
        page_choice_2 = 1 - page_choice_2;
        if (page_choice_2 != 0) {
            set_up_control(2, &DAT_0071aa98, 0, 0, 0xb, 0, 0);
        }
        else {
            set_up_control(2, &DAT_0071aa9c, 0, 0, 9, 0, 0);
        }
        show_page(0);
        break;
    }
}
