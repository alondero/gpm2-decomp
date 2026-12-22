// MATCH: exact
// Oracle function at virtual address 0x00494020.

extern unsigned short race_flags;
void FUN_004877e0();
void show_page();

void FUN_00494020()
{
    if (race_flags & 8) {
    } else {
        FUN_004877e0();
        show_page(0);
    }
}
