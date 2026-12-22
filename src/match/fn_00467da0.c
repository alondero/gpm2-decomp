// MATCH: exact
// Oracle function at virtual address 0x00467da0.

extern unsigned char DAT_00681190;
void show_car_report_page();

void return_to_car_report()
{
    if (DAT_00681190 == 1) {
        show_car_report_page(4);
    } else {
        show_car_report_page(3);
    }
}
