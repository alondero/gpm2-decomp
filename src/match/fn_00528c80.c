// MATCH: exact
// Oracle function at virtual address 0x00528c80.

extern int network_player[];
extern int network_mode;
extern int DAT_00589fa4;
extern unsigned char DAT_0067db2a;
extern int control_pictures;
extern int page_button_pictures;
extern int control_count;
extern unsigned char DAT_0071c51c;
void FUN_004f8bf0();
void load_backdrop();
void no_key_action();
void FUN_0052a7a0();
void FUN_00528d40();
void open_page(int a1, int a2, int a3);
void add_control();
void disable_control(int param_1);
void show_page(int a1);

void FUN_00528c80()
{
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    control_pictures = page_button_pictures;
    load_backdrop("dumgame.pcx", 4);
    open_page((int)FUN_00528d40, (int)FUN_0052a7a0, (int)no_key_action);
    add_control(2, (int)&DAT_0071c51c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (network_mode != 0 && DAT_00589fa4 != 0xc8 && network_player[0] != DAT_00589fa4) {
        disable_control(control_count - 1);
    }
    show_page(0);
}
