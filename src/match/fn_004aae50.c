// MATCH: exact
// Oracle function at virtual address 0x004aae50.

extern unsigned int active_control;
int FUN_004aae80(void);
int show_start_lights_page(void);
int FUN_00526e60(void);

void failed_to_qualify_page_action(void)
{
    if (active_control != 0) {
        FUN_004aae80();
        FUN_00526e60();
        show_start_lights_page();
    }
}
