// MATCH: exact
// Oracle function at virtual address 0x00519670.

extern int network_player;
extern int network_mode;
extern int DAT_00589fa4;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern short player_team;
extern int DAT_00713cf0;
extern char DAT_0071c1f0[];
extern int active_control;
void load_file();
void FUN_0044fe20();
void FUN_004e8650();
void send_packet();
void FUN_00509e50();
void FUN_00519760();
void FUN_0052bcb0();
void FUN_00533b50();

void FUN_00519670(void)
{
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (network_mode != 0 && network_player + 0 == DAT_00589fa4) {
            send_packet(0x64, 0, 0xfe, 0, &player_team, 1);
            FUN_0044fe20(1, 1);
            FUN_00509e50(0x7f02);
        }
        if (DAT_00645d02 == 10) {
            FUN_004e8650();
        } else if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        } else {
            load_file((int)DAT_0071c1f0, DAT_00713cf0, 0x5a68);
            FUN_00533b50();
            FUN_00519760();
        }
        break;
    }
}
