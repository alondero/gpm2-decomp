// MATCH: exact
// Oracle function at virtual address 0x004793d0.

extern unsigned int network_mode;
int show_sponsor_zones_page(int param_1);
int FUN_00502670();
int start_network_transfer(unsigned int target, unsigned int flags, unsigned int *header, int mode);
int FUN_00509ed0(void);

void FUN_004793d0(void)
{
    unsigned int val_8;
    unsigned int unused_1;
    unsigned char the_text[16];

    if (network_mode != 0) {
        FUN_00509ed0();
        val_8 = 0x4d;
        start_network_transfer(0xfe, 0, the_text, FUN_00502670);
        goto prompt_done;
    }
    else {
        show_sponsor_zones_page(1);
    }
prompt_done:
    ;
}
