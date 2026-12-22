// MATCH: exact
// Oracle function at virtual address 0x0044f4e0.

void show_page_under_panel();
void stop_page_timer();
void refresh_area();

void FUN_0044f4e0(int param_1)
{
    show_page_under_panel(4);
    stop_page_timer();
    if ((param_1 & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
}
