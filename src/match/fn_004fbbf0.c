// MATCH: exact
// Oracle function at virtual address 0x004fbbf0.

extern unsigned int testing_car;
extern unsigned int DAT_0058a5fc;
extern unsigned int DAT_0058a600;
extern unsigned int active_control;
int team_car(int seat, int team);
int next_seat_with_car(int seat);
int show_testing_page(void);
int FUN_004fbcb0(void);
int FUN_004fccf0(void);

void test_report_page_action(void)
{
    switch(active_control) {
    case 0:
        break;
    case 1:
        if (DAT_0058a5fc == 0) {
            DAT_0058a5fc = 2;
        }
        else {
            DAT_0058a5fc = DAT_0058a5fc - 1;
        }
        DAT_0058a5fc = next_seat_with_car(DAT_0058a5fc);
        if (DAT_0058a5fc == -1) {
            FUN_004fbcb0();
            FUN_004fccf0();
        }
        else {
            testing_car = team_car(DAT_0058a5fc, DAT_0058a600);
            show_testing_page();
        }
        break;
    default:
        ;
    }
}
