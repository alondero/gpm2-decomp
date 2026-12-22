// MATCH: exact
// Oracle function at virtual address 0x0052aa10.

extern short focus_car;
extern unsigned char DAT_0067db2a;
extern int page_choice_1;
extern int common_button_pictures;
extern int control_pictures;
extern int page_button_pictures;
void FUN_0050ac70();
void FUN_004f8bf0();
void load_backdrop();
void FUN_0052aa70();

void FUN_0052aa10()
{
    FUN_0050ac70();
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    page_choice_1 = focus_car;
    control_pictures = page_button_pictures;
    control_pictures = common_button_pictures;
    load_backdrop("dumgame.pcx", 4);
    FUN_0052aa70(focus_car);
}
