// MATCH: exact
// Oracle function at virtual address 0x004793d0.

extern unsigned int network_mode;
int show_sponsor_zones_page(int transfer_came);
int finish_network_transfer();
int start_network_transfer(unsigned int target, unsigned int flags, unsigned int *header, int mode);
int wait_for_other_players(void);

void open_sponsor_zones_page(void)
{
    unsigned int val_8;
    unsigned int unused_1;
    unsigned char the_text[16];

    if (network_mode != 0) {
        wait_for_other_players();
        val_8 = 0x4d;
        start_network_transfer(0xfe, 0, the_text, finish_network_transfer);
        goto prompt_done;
    }
    else {
        show_sponsor_zones_page(1);
    }
prompt_done:
    ;
}
