// MATCH: exact
// Oracle function at virtual address 0x005191d0.

extern unsigned char DAT_0067db2a;
extern int page_button_pictures;
extern int control_pictures;
extern int page_choice_1;
extern int network_mode;
extern int DAT_00589fa4;
extern int network_player;
extern int control_count;
extern int main_window;
extern unsigned char DAT_0071c170[];
int palette_is_black();
void FUN_004a2050();
int no_key_action();
void FUN_0050ac70();
void FUN_004edd10();
void FUN_004f8bf0();
void FUN_00519340();
void FUN_00525ae0();
void FUN_0052aa10();
void open_page();
int FUN_00519670();
int FUN_00519530();
void add_control();
void disable_control();
void show_page();
void store_window();

void FUN_005191d0(void)
{
    if (palette_is_black() != 0) {
        FUN_004a2050((int)no_key_action, 0);
    }
    FUN_0050ac70();
    FUN_004edd10(0);
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    control_pictures = page_button_pictures;
    switch (page_choice_1) {
    case 2:
    case 12:
        FUN_00519340(page_choice_1);
        break;
    case 10:
        FUN_00525ae0();
        break;
    case 4:
        FUN_0052aa10();
        break;
    default:
        open_page((int)FUN_00519530, (int)FUN_00519670, (int)no_key_action);
        add_control(2, (int)DAT_0071c170, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        if (network_mode != 0 && DAT_00589fa4 != 0xc8 && network_player != DAT_00589fa4) {
            disable_control(control_count - 1);
        }
        show_page(0);
        break;
    }
    store_window(0, main_window);
}
