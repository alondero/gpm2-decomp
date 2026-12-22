// MATCH: exact
// Oracle function at virtual address 0x004de790.

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
extern unsigned int page_choice_3;
extern unsigned char DAT_0071a8c0;
extern unsigned char DAT_0071a8c4;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_mail_from(void);
int mail_from_action(void);

void show_mail_from(unsigned char team, unsigned int param_2)
{
    DAT_005c9489 = team;
    DAT_005c9488 = (unsigned char)param_2;
    page_choice_3 = param_2;
    open_page(draw_mail_from, mail_from_action, ignore_key);
    add_control(1, &DAT_0071a8c0, 0x23a, 0x167, 0, 0x402e, 0, 7, 0);
    add_control(2, &DAT_0071a8c4, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
