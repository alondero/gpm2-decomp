// MATCH: exact
// Oracle function at virtual address 0x0050bcc0.

extern int network_mode;
extern short DAT_0066d3bc;
extern short DAT_0066de62;
extern unsigned char DAT_0066d260;
extern short DAT_0067d82e;
extern short two_cars_view_on;
extern char session_started;
extern int control_pictures;
extern int page_button_pictures;
void FUN_004076a0();
void open_race_page();
void resume_race_clock();
void FUN_0050bd90();
void FUN_0050be40();
void FUN_0050c2f0();
void load_race_pictures();
void add_system_menu();
void open_two_cars_page();
void send_car_action();

void FUN_0050bcc0(void)
{
    FUN_004076a0();
    if (network_mode != 0) {
        send_car_action(0, 0, 0x73, 0, 0);
    }
    FUN_0050bd90();
    FUN_0050be40(0);
    DAT_0066d3bc = 0;
    DAT_0066de62 = 0;
    DAT_0066d260 = 0;
    DAT_0067d82e = 0;
    control_pictures = page_button_pictures;
    FUN_0050c2f0();
    if (two_cars_view_on != 0) {
        open_two_cars_page();
    } else {
        load_race_pictures();
        open_race_page();
        if (network_mode != 0 && network_mode == 2) {
            add_system_menu();
        }
        if (session_started != 0) {
            resume_race_clock();
        }
    }
}
