// MATCH: exact
// Oracle function at virtual address 0x00416e90.

extern int network_mode;
extern int page_choice_1;
extern char staff_kind;
int close_panel();
int show_driver_offer_page();
int show_area();
int FUN_00502670();
int FUN_00506b90();
int FUN_00509ed0();

void FUN_00416e90()
{
    int aa[6];

    staff_kind = 8;
    if (network_mode != 0) {
        close_panel(4);
        show_area(0, 0, 0x280, 0x1cc);
        FUN_00509ed0();
        aa[4] = 0x47;
        aa[0] = staff_kind;
        aa[2] = page_choice_1;
        FUN_00506b90(0xfe, 0, aa, FUN_00502670);
    } else {
        show_driver_offer_page();
    }
}
