// MATCH: exact
// Oracle function at virtual address 0x00402ac0.

extern char menu_mode;
extern char ui_mode;
extern unsigned char DAT_00715084;
void run_delayed_call();
void run_page_timer();
void count_minute();
void FUN_00450650();
void FUN_004506e0();
void FUN_00451410();
void FUN_004b33f0();
void FUN_004ee1b0();
void FUN_00504870();
void poll_link_messages();

void run_timer(int timer)
{
    if (DAT_00715084 != 0) {
        return;
    } else {
        DAT_00715084 = 1;
    }
    if (timer == 0xb) {
        FUN_004506e0();
    } else if (timer == 10) {
        FUN_00450650();
    } else if (timer == 3) {
        run_delayed_call();
    } else if (timer == 0x47) {
        FUN_004b33f0();
    } else if (timer == 1) {
        switch (ui_mode) {
        case 0xb:
        case 100:
            run_page_timer(2);
            break;
        case 10:
            run_page_timer(3);
            break;
        case 0xc:
            if (menu_mode == 10) {
                run_page_timer(3);
            } else {
                run_page_timer(2);
            }
            break;
        }
    } else if (timer == 6) {
        count_minute();
    } else if (timer == 0x1f) {
        FUN_004ee1b0();
    } else if (timer == 0xc) {
        FUN_00451410();
    } else if (timer == 0x1e) {
        FUN_00504870();
    } else if (timer == 0x11) {
        poll_link_messages();
    }
    DAT_00715084 = 0;
}
