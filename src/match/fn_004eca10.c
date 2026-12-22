// MATCH: exact
// Oracle function at virtual address 0x004eca10.

extern unsigned int active_control;
int stop_page_timer(void);
int FUN_004c3df0(void);

void FUN_004eca10(void)
{
    if (active_control != 0) {
        stop_page_timer();
        FUN_004c3df0();
    }
}
