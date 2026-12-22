// MATCH: exact
// Oracle function at virtual address 0x0040b0a0.

extern int network_mode;
extern short page_context;
extern short race_index;
extern char DAT_006b4710;
extern short DAT_006b4724;
extern char DAT_006b472c;
extern short DAT_006b4740;
extern char DAT_006b9550;
extern unsigned char DAT_006ba645;
extern char DAT_006ba6e3;
extern int DAT_006be73c;
extern int control_pictures;
extern char DAT_00715428;
extern char DAT_0071542c;
extern char DAT_00715430;
extern unsigned char DAT_00716fc0;
extern int control_count;
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);
int FUN_0040b2f0();
int FUN_0040b310(void);
int FUN_0040bc70(void);
int FUN_0042bf40();
int open_page(int a1, int a2, int a3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e780(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int show_page(int a1);
int disable_control(int param_1);
int add_icon_bar();
int FUN_004ab610(void);
int random_music(void);

void show_main_page(void)
{
    int local_8;

    local_8 = 0;
    control_pictures = DAT_006be73c;
    FUN_004082b0(0, 0, 0, 0, 4);
    if (network_mode != 0) {
        FUN_0042bf40();
    }
    DAT_006b9550 = race_index & 7;
    DAT_006ba6e3 = 0;
    random_music();
    DAT_006ba645 = 0;
    page_context = 0;
    open_page((void *)FUN_0040b2f0, (void *)FUN_0040b310, (void *)FUN_0040bc70);
    for (; local_8 < 9; local_8 = local_8 + 1) {
        if ((unsigned char)(&DAT_00716fc0)[local_8] > 1) {
            FUN_0044e780(local_8, (int)*(short *)(&DAT_006b4710 + local_8 * 2),
                (int)*(short *)(&DAT_006b472c + local_8 * 2), 0x3c, 0x2c, local_8 + 0x31);
        }
        else {
            add_control(0, &DAT_00715428, (int)*(short *)(&DAT_006b4710 + local_8 * 2),
                (int)*(short *)(&DAT_006b472c + local_8 * 2), 0, local_8 + 0x31, 0, local_8 * 2 + 1, 0
                );
        }
    }
    local_8 = 9;
    if (1 < (unsigned char)(&DAT_00716fc0)[local_8]) {
        FUN_0044e780(0xfffffffe, (int)*(short *)(&DAT_006b4710 + local_8 * 2),
            (int)*(short *)(&DAT_006b472c + local_8 * 2), 0x3c, 0x2c, 0x3d);
    }
    local_8 = 10;
    if (1 < (unsigned char)(&DAT_00716fc0)[local_8]) {
        FUN_0044e780(0xfffffffd, (int)*(short *)(&DAT_006b4710 + local_8 * 2),
            (int)*(short *)(&DAT_006b472c + local_8 * 2), 0x3c, 0x2c, 0x2d);
    }
    else {
        add_control(0, &DAT_0071542c, (int)DAT_006b4724, (int)DAT_006b4740, 0, 0x2d, 0, 0xfffffffb, 0);
    }
    add_control(0, &DAT_00715430, 10, 0x154, 0, 0x20, 0, 0xffffffff, 0);
    if (network_mode != 0) {
        disable_control(control_count - 1);
    }
    if (FUN_004ab610() == 1) {
        disable_control(control_count - 1);
    }
    add_icon_bar();
    show_page(0);
}
