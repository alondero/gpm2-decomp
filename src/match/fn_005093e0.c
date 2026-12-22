// MATCH: exact
// Oracle function at virtual address 0x005093e0.

extern char has_baton;
extern int DAT_0055dbcc;
extern int network_player;
extern int DAT_0057b3c8;
extern int ticks_without_baton;
extern int DAT_0071b998;
extern int DAT_0071b99c;
void write_link_packet();
void link_failed();

void watch_serial_link(void)
{
    int pp;

    pp = DAT_0055dbcc;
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
        pp = DAT_0057b3c8;
    }
    ticks_without_baton++;
    if (ticks_without_baton > pp) {
        write_link_packet(1, 0);
    }
}
