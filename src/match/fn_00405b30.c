// MATCH: exact
// Oracle function at virtual address 0x00405b30.

extern unsigned int DAT_006be6f0;
extern unsigned int DAT_006be6f4;
extern unsigned int panel_y;
extern unsigned int DAT_006dc704;
extern unsigned int panel_x;
extern unsigned char ui_mode;
extern unsigned int panel_height;
extern unsigned int panel_width;
extern unsigned int DAT_006f7374;
extern unsigned char DAT_00713d00;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned int DAT_00715094;
extern unsigned char DAT_007153fc;
extern unsigned int DAT_0071b33c;
extern unsigned int _DAT_006e8b00;
int FUN_00407980(void);
int FUN_00408280(unsigned int param_1);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00451550(void);
int FUN_004f50e0(int param_1);
int strcpy();

void FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6)
{
    if (DAT_0071b33c != 0) {
        FUN_004f50e0(0);
    }
    FUN_00451550();
    _DAT_006e8b00 = (unsigned int)(unsigned char)DAT_007153fc;
    panel_control_count = 0;
    panel_flags = 0;
    DAT_00715094 = 0;
    panel_control = 9999;
    DAT_006be6f0 = param_5;
    DAT_006be6f4 = param_6;
    strcpy(&DAT_00713d00, param_1);
    FUN_00411bf0(&DAT_00713d00);
    panel_width = param_2 & 0xffe0;
    panel_height = param_3 & 0xffe0;
    if ((param_4 & 2) != 0) {
        panel_x = 0x28;
    }
    else {
        if ((param_4 & 4) != 0) {
            panel_x = 600 - panel_width;
        }
        else {
            panel_x = 0x280 - panel_width >> 1;
        }
    }
    panel_y = 0x32;
    if ((param_4 & 1) != 0) {
        panel_x = 0x10;
        panel_y = 0x20;
        panel_width = 0x260;
        panel_height = 0x1a0;
    }
    DAT_006f7374 = DAT_006dc704;
    FUN_00407980();
    ui_mode = 10;
    if ((param_4 & 8) != 0) {
        panel_flags = panel_flags | 8;
    }
    else {
        FUN_00408280(1);
    }
}
