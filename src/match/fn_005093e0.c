// MATCH: exact
// Oracle function at virtual address 0x005093e0.

extern char has_baton;
extern int DAT_0055dbcc;
extern int network_player;
extern int DAT_0057b3c8;
extern int DAT_0057b3cc;
extern int DAT_0071b998;
extern int DAT_0071b99c;
void write_link_packet();
void FUN_0050a530();

void FUN_005093e0(void)
{
    int pp;

    pp = DAT_0055dbcc;
    if (DAT_0071b998 > 0) {
        DAT_0071b998++;
        if (DAT_0071b998 > 0xd3) {
            if (network_player == 0) {
                FUN_0050a530(3);
            } else {
                FUN_0050a530(1);
            }
            return;
        }
        if (DAT_0071b99c > 0) {
            DAT_0071b99c++;
            if (DAT_0071b99c > 0x33) {
                FUN_0050a530(2);
            }
        }
    }
    if (has_baton == 0) {
        return;
    }
    if (network_player == 0) {
        pp = DAT_0057b3c8;
    }
    DAT_0057b3cc++;
    if (DAT_0057b3cc > pp) {
        write_link_packet(1, 0);
    }
}
