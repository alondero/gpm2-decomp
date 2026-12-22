// MATCH: exact
// Oracle function at virtual address 0x004f4b30.

int close_window(int param_1);

void close_windows(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 7; local_8 = local_8 + 1) {
        close_window(local_8);
    }
}
