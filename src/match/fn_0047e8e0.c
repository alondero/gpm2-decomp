// MATCH: exact
// Oracle function at virtual address 0x0047e8e0.

extern int page_choice_1;
extern int DAT_006b7430;
extern unsigned int control_count;
extern char DAT_007186e0;
extern char DAT_007186e4;
extern char DAT_007186e8;
extern char DAT_007186ec;
extern char DAT_007186f0;
extern char DAT_007186f4;
extern char DAT_007186f8;
extern char DAT_007186fc;
extern char DAT_00718700;
extern char DAT_00718704;
extern char DAT_00718708;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int add_icon_bar(void);
int draw_sponsors_time_page(void);
int sponsors_time_page_action(void);

void show_sponsors_time_page(void)
{
    int local_64;
    int local_60;
    int local_5c [22];

    local_5c[0] = 0x31;
    local_5c[1] = 0x71;
    local_5c[2] = 0x32;
    local_5c[3] = 0x77;
    local_5c[4] = 0x33;
    local_5c[5] = 0x65;
    local_5c[6] = 0x34;
    local_5c[7] = 0x72;
    local_5c[8] = 0x35;
    local_5c[9] = 0x74;
    local_5c[10] = 0x36;
    local_5c[0xb] = 0x79;
    local_5c[0xc] = 0x37;
    local_5c[0xd] = 0x75;
    local_5c[0xe] = 0x38;
    local_5c[0xf] = 0x69;
    local_5c[0x10] = 0x39;
    local_5c[0x11] = 0x6f;
    local_5c[0x12] = 0x30;
    local_5c[0x13] = 0x70;
    local_64 = 0;
    open_page(draw_sponsors_time_page, sponsors_time_page_action, ignore_key);
    add_control(0, &DAT_007186e0, 0x23a, 0xd1, 2, 0, 1, 0xb, 0);
    add_control(0, &DAT_007186e4, 0x23a, 0x103, 2, 0, 1, 7, 0);
    add_control(0, &DAT_007186e8, 0x23a, 0x135, 2, 0, 1, 5, 0);
    add_control(0, &DAT_007186ec, 0x23a, 0x167, 2, 0, 1, 9, 0);
    add_control(0, &DAT_007186f0, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, &DAT_007186f4, 500, 0x199, 2, 0x4027, 1, 0xd, 0);
    if (page_choice_1 + 10 >= 0x1a) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, &DAT_007186f8, 0x1ae, 0x199, 2, 0x4025, 1, 0xf, 0);
    if (page_choice_1 - 10 < 0) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, &DAT_007186fc, 0x113, 0x48, 0, 0x3d, 0, 0, 8);
    add_control(0, &DAT_00718700, 0xff, 0x48, 0, 0x2d, 0, 0, 0x10);
    for (local_60 = 0; (local_60 < 10 && (page_choice_1 + local_60 < 0x1a)); local_60 = local_60 + 1) {
        local_5c[0x14] = 0xd2;
        local_5c[0x15] = local_64 * 0x14 + 0x9b;
        add_control((&DAT_006b7430)[local_60], &DAT_00718704, 0xdc + local_5c[0x14], local_5c[0x15] - 2, 0,
            local_5c[local_64 * 2], 0, 0, 8);
        add_control((&DAT_006b7430)[local_60], &DAT_00718708, local_5c[0x14] + 200, local_5c[0x15] - 2, 0,
            local_5c[local_64 * 2 + 1], 0, 0, 0x10);
        FUN_0044e980((&DAT_006b7430)[local_60], local_5c[0x14] + 0x46, local_5c[0x15], 0x82, 0x10);
        local_64 = local_64 + 1;
    }
    add_icon_bar();
    show_page(0);
}
