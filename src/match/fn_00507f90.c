// MATCH: exact
// Oracle function at virtual address 0x00507f90.

extern int DAT_005498b4;
extern int network_mode;
int set_cursor();
int wait_for_messages();

void wait_for_network(int param_1)
{
    int pp;

    if (network_mode == 0x63 || network_mode == 1) {
        pp = set_cursor(0x7f02);
        DAT_005498b4 = 1;
        wait_for_messages(param_1);
        DAT_005498b4 = 0;
        set_cursor(pp & 0xffff);
    }
}
