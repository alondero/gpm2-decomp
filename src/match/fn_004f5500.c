// MATCH: exact
// Oracle function at virtual address 0x004f5500.

int redraw_window(int param_1);

void FUN_004f5500(void)
{
    int local_8;

    for (local_8 = 1; local_8 < 7; local_8 = local_8 + 1) {
        redraw_window(local_8);
    }
}
