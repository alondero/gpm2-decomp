// MATCH: exact
// Oracle function at virtual address 0x004ce7e0.

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char DAT_00719944;
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_career_end_page(void);
int career_end_page_action(void);

void show_career_end_page(void)
{
    if ((network_mode != 0) && (network_player == 0)) {
    }
    if (network_mode != 0) {
    }
    open_page(draw_career_end_page, career_end_page_action, no_key_action);
    add_control(0, &DAT_00719944, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
