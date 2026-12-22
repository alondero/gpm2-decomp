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
int start_page_timer(unsigned int param_1, unsigned int param_2);
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int FUN_0047a060(int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0047a1a0(int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0047a4d0(int param_1);
int draw_sponsor_deal_page(void);
int sponsor_deal_page_action(void);

void show_sponsor_deal_page(int param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4)
{
    int local_4;

    local_4 = 0;
    DAT_0067dc07 = (unsigned char)param_1;
    DAT_00680395 = (unsigned char)param_2;
    DAT_00680394 = param_4;
    DAT_0067dc08 = param_3;
    FUN_0047a1a0(param_2, param_1, graphics_buffer + 20000);
    open_page(draw_sponsor_deal_page, sponsor_deal_page_action, ignore_key);
    add_control(0, &DAT_00718668, 500, 0x199, 0, 0x400d, 0, 0xd, 0);
    add_control(0, &DAT_0071866c, 0x23a, 0x199, 0, 0x401b, 0, 1, 0);
    show_page(0);
    FUN_0047a060((int)player_team, 0, DAT_00680395, DAT_0067dc07, 0);
    start_page_timer(FUN_0047a4d0, 3);
}
