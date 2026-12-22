// MATCH: exact
// Oracle function at virtual address 0x00465a70.

extern int pressed_key;
extern int active_control;
extern int page_handler;

void car_report_page_key()
{
    if (pressed_key == 0x20) {
        active_control = 8;
        (*(void (*)())page_handler)();
        pressed_key = 0;
    }
}
