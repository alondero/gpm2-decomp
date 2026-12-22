// MATCH: exact
// Oracle function at virtual address 0x00509ed0.

extern int network_mode;
void show_awaiting_data_notice();

void wait_for_other_players()
{
    if (network_mode == 0x63 || network_mode == 1) {
        show_awaiting_data_notice();
    }
}
