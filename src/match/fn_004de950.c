// MATCH: exact
// Oracle function at virtual address 0x004de950.

extern unsigned char races_in_season;
extern unsigned short season_tracks;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
extern unsigned char DAT_0071a8c8;
extern unsigned char DAT_0071a8cc;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_diary_page(void);
int diary_page_action(void);

void show_diary_page(void)
{
    int local_4c;
    unsigned int local_48 [17];

    local_4c = 0;
    local_48[0] = 0x31;
    local_48[1] = 0x32;
    local_48[2] = 0x33;
    local_48[3] = 0x34;
    local_48[4] = 0x35;
    local_48[5] = 0x36;
    local_48[6] = 0x37;
    local_48[7] = 0x38;
    local_48[8] = 0x39;
    local_48[9] = 0x30;
    local_48[10] = 0x71;
    local_48[0xb] = 0x77;
    local_48[0xc] = 0x65;
    local_48[0xd] = 0x72;
    local_48[0xe] = 0x74;
    local_48[0xf] = 0x79;
    local_48[0x10] = 0x75;
    control_pictures = page_button_pictures;
    open_page(draw_diary_page, diary_page_action, ignore_key);
    add_control(0, &DAT_0071a8c8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (local_4c = 0; local_4c < (int)(unsigned int)races_in_season; local_4c = local_4c + 1) {
        add_control((int)(short)(&season_tracks)[local_4c], &DAT_0071a8cc, 0x2a, local_4c * 0x14 + 0x6c, 1,
            local_48[local_4c], 0, 0x55, 0x8000);
    }
    add_icon_bar();
    show_page(0);
}
