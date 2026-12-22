// MATCH: exact
// Oracle function at virtual address 0x005093e0.

extern char has_baton;
extern int baton_wait_ticks;
extern int network_player;
extern int baton_hold_ticks;
extern int ticks_without_baton;
extern int DAT_0071b998;
extern int DAT_0071b99c;
void write_link_packet();
void link_failed();

void watch_serial_link(void)
{
    int pp;

    pp = baton_wait_ticks;
    if (DAT_0071b998 > 0) {
        DAT_0071b998++;
        if (DAT_0071b998 > 0xd3) {
            if (network_player == 0) {
                link_failed(3);
            } else {
                link_failed(1);
            }
            return;
        }
        if (DAT_0071b99c > 0) {
            DAT_0071b99c++;
            if (DAT_0071b99c > 0x33) {
                link_failed(2);
            }
        }
    }
    if (has_baton == 0) {
        return;
    }
    if (network_player == 0) {
        pp = baton_hold_ticks;
    }
    ticks_without_baton++;
    if (ticks_without_baton > pp) {
        write_link_packet(1, 0);
    }
}
