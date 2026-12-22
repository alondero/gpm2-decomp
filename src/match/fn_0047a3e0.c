// MATCH: exact
// Oracle function at virtual address 0x0047a3e0.

extern unsigned char DAT_0067dc07;
extern int DAT_0067dc08;
extern unsigned char DAT_00680394;
extern unsigned char DAT_00680395;
extern short player_team;
extern int graphics_buffer;
extern unsigned char DAT_00718668;
extern unsigned char DAT_0071866c;
int start_page_timer(unsigned int callback, unsigned int rate);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_car_sponsor(int team, int place, int position, unsigned int sponsor, int redraw);
int FUN_0047a1a0(int position, unsigned int block, unsigned int buffer);
int FUN_0047a4d0(int redraw);
int draw_sponsor_deal_page(void);
int sponsor_deal_page_action(void);

void show_sponsor_deal_page(int block, unsigned int position, unsigned int param_3, unsigned char param_4)
{
    int local_4;

    local_4 = 0;
    DAT_0067dc07 = (unsigned char)block;
    DAT_00680395 = (unsigned char)position;
    DAT_00680394 = param_4;
    DAT_0067dc08 = param_3;
    FUN_0047a1a0(position, block, graphics_buffer + 20000);
    open_page(draw_sponsor_deal_page, sponsor_deal_page_action, ignore_key);
    add_control(0, &DAT_00718668, 500, 0x199, 0, 0x400d, 0, 0xd, 0);
    add_control(0, &DAT_0071866c, 0x23a, 0x199, 0, 0x401b, 0, 1, 0);
    show_page(0);
    draw_car_sponsor((int)player_team, 0, DAT_00680395, DAT_0067dc07, 0);
    start_page_timer(FUN_0047a4d0, 3);
}
