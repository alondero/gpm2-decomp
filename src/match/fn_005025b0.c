// MATCH: exact
// Oracle function at virtual address 0x005025b0.

extern int arriving_header;
extern int DAT_0056c6c0;
extern int arriving_sent[];
extern int arriving_done;
extern int DAT_0056c6d0[];
extern int DAT_0056c6e4[];
extern int player_team;
void finish_network_transfer();
int send_packet();

void FUN_005025b0()
{
    int count;

    count = 0;
    if (arriving_sent[0] == 0 && arriving_done == 0) {
        return;
    }
    while (arriving_sent[0] > arriving_done) {
        arriving_done++;
        DAT_0056c6e4[count * 6] = 1;
        if (DAT_0056c6c0 == 0x75) {
            DAT_0056c6d0[count * 6] = 0;
        } else {
            DAT_0056c6d0[count * 6] = 1;
        }
        finish_network_transfer(&arriving_header);
        count++;
    }
    send_packet(0x78, 0, 0xfe, 0, &player_team, 2);
}
