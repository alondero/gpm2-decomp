// MATCH: exact
// Oracle function at virtual address 0x0044f4e0.

void FUN_00405af0();
void stop_page_timer();
void refresh_area();

void FUN_0044f4e0(int param_1)
{
    FUN_00405af0(4);
    stop_page_timer();
    if ((param_1 & 4) == 0) {
        refresh_area(0, 0, 0x280, 0x1cb);
    }
}
