// MATCH: exact
// Oracle function at virtual address 0x0044cfd0.

extern int network_player;
extern unsigned char network_players;
extern char DAT_00589f1c[];
extern char DAT_0069c930[];
void FUN_00509b10();
int FUN_00538510();
int memcpy();

void FUN_0044cfd0()
{
    char aa[16];

    FUN_00509b10("DP_MSG_DPLAY_DATA sent");
    aa[0] = 2;
    aa[1] = network_players;
    memcpy(&aa[2], DAT_0069c930, 0xe);
    FUN_00538510(*(int *)&DAT_00589f1c[network_player * 34], 0, 1, aa, 0x10);
}
