// MATCH: exact
// Oracle function at virtual address 0x0052bcb0.

extern int DAT_0054df34;
extern int network_player;
extern int network_mode;
extern short DAT_0067d9d6;
void FUN_00480420();
void FUN_00523130();
void send_race_action();
void FUN_0052bd30();

void FUN_0052bcb0()
{
    if (DAT_0054df34 == 0) {
        FUN_00480420();
    } else {
        if (network_mode != 0) {
            FUN_00523130();
        }
        send_race_action(0, 0, 0xc, 0, 0);
        if (network_mode != 0 && network_player != 0) {
            DAT_0067d9d6 = 0;
            return;
        } else {
            FUN_0052bd30();
        }
    }
}
