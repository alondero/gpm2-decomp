// MATCH: exact
// Oracle function at virtual address 0x004eafd0.

extern short DAT_00645d02;
extern int active_control;
int stop_page_timer(void);
int FUN_004c3df0(void);
int FUN_004e8400(void);

void FUN_004eafd0(void)
{
    if (active_control != 0) {
        stop_page_timer();
        switch ((int)DAT_00645d02) {
        case 0:
            FUN_004e8400();
            break;
        case 10:
            FUN_004c3df0();
            break;
        }
    }
}
