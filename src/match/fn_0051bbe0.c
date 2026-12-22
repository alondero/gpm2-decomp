// MATCH: exact
// Oracle function at virtual address 0x0051bbe0.

extern int active_control;
extern int network_mode;
extern int DAT_0054dfbc;
extern int DAT_00589fa4;
extern int network_player;
extern char player_team[];
extern int DAT_00713cf0;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern signed char DAT_0067db2b;
extern unsigned char DAT_00645fd0;
void send_packet();
void FUN_00407920();
void load_file();
void FUN_00533b50();
void FUN_00518c50();
void FUN_0052bcb0();
void FUN_00480420();
void FUN_004875a0();
void FUN_005117d0();
void FUN_00487f10();
void FUN_00513270();
int FUN_0051bd00();
void FUN_005131c0();

void FUN_0051bbe0(void)
{
    if (active_control != 0) {
        if (network_mode != 0 && DAT_0054dfbc != 0xc && network_player == DAT_00589fa4) {
            send_packet(0x64, 0, 0xfe, 0, player_team, 1);
        }
        FUN_00407920();
        load_file("tinycars.edy", DAT_00713cf0, 0x5a68);
        if (DAT_00645d02 == 1) {
            FUN_00533b50();
            if (DAT_0067d9d6 != 0) {
                FUN_00518c50();
                FUN_0052bcb0();
            } else {
                FUN_00480420();
                if (DAT_0067db2b == 1) {
                    FUN_004875a0();
                }
            }
        } else {
            FUN_005117d0();
            FUN_00487f10();
            if (network_mode != 0) {
                if (network_player == 0) {
                    DAT_00645fd0 = 0;
                    FUN_00513270();
                    goto end;
                }
            } else {
                FUN_005131c0(0, FUN_0051bd00(0), 1);
            }
        }
    end:
        ;
    }
}
